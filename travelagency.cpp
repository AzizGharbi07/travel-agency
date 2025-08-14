#include "travelagency.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>
#include <QMessageBox>
#include "booking.h"

TravelAgency::TravelAgency(QObject *parent) : QObject(parent) {}

TravelAgency::~TravelAgency() {
    // Smart pointers benötigen kein explizites Löschen
}

bool TravelAgency::readFile(QString path) {
    allBookings.clear();
    allCustomers.clear();
    allTravels.clear();

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(nullptr, "Fehler", "Datei konnte nicht geöffnet werden: " + file.errorString());
        return false;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        QMessageBox::critical(nullptr, "Fehler", "JSON Parse Fehler: " + parseError.errorString());
        return false;
    }

    if (!doc.isArray()) {
        QMessageBox::critical(nullptr, "Fehler", "JSON-Dokument sollte ein Array sein");
        return false;
    }

    QJsonArray bookingsArray = doc.array();
    qDebug() << "Anzahl der Buchungseinträge im Array:" << bookingsArray.size();

    for (int i = 0; i < bookingsArray.size(); i++) {
        QJsonValue bookingVal = bookingsArray[i];
        if (!bookingVal.isObject()) {
            qDebug() << "Eintrag" << i << "ist kein Objekt, überspringe";
            continue;
        }

        QJsonObject bookingObj = bookingVal.toObject();

        // ID - als String behandeln
        QString idStr = bookingObj["id"].toString();
        QUuid uuid = QUuid(idStr);
        long id = uuid.data1;

        // Preis
        double price = bookingObj["price"].toDouble();

        // Datum
        QString fromDateStr = bookingObj["fromDate"].toString();
        QString toDateStr = bookingObj["toDate"].toString();

        QDate fromDate = QDate::fromString(fromDateStr, "yyyyMMdd");
        QDate toDate = QDate::fromString(toDateStr, "yyyyMMdd");

        if (!fromDate.isValid() || !toDate.isValid()) {
            qDebug() << "Ungültiges Datum in Buchung" << i << ":" << fromDateStr << "oder" << toDateStr;
            continue;
        }

        // Travel-ID
        long travelId = bookingObj["travelId"].toInt();

        // Customer-ID
        long customerId = bookingObj["customerId"].toInt();

        // Kundennamen
        QString firstName = bookingObj["customerFirstName"].toString();
        QString lastName = bookingObj["customerLastName"].toString();
        QString customerName = firstName + " " + lastName;

        // Typ
        QString type = bookingObj["type"].toString();

        // Kunde erstellen (falls neu)
        auto customer = findCustomer(customerId);
        if (!customer) {
            customer = std::make_shared<Customer>(customerId, customerName);
            allCustomers.push_back(customer);
            qDebug() << "Neuer Kunde erstellt:" << customerId << customerName;
        }

        // Reise erstellen (falls neu)
        auto travel = findTravel(travelId);
        if (!travel) {
            travel = std::make_shared<Travel>(travelId, customerId);
            allTravels.push_back(travel);
            customer->addTravel(travel);
            qDebug() << "Neue Reise erstellt:" << travelId << "für Kunde" << customerId;
        }

        // Buchung erstellen
        std::shared_ptr<Booking> booking = nullptr;

        if (type == "Flight") {
            double fromLat = bookingObj["fromDestLatitude"].toDouble();
            double fromLon = bookingObj["fromDestLongitude"].toDouble();
            double toLat = bookingObj["toDestLatitude"].toDouble();
            double toLon = bookingObj["toDestLongitude"].toDouble();

            booking = std::make_shared<FlightBooking>(id, price, fromDate, toDate, travelId,
                                                      bookingObj["fromDest"].toString(),
                                                      bookingObj["toDest"].toString(),
                                                      bookingObj["airline"].toString(),
                                                      bookingObj["bookingClass"].toString(),
                                                      Coordinate(fromLat, fromLon),
                                                      Coordinate(toLat, toLon));
        }
        else if (type == "Hotel") {
            double lat = bookingObj["hotelLatitude"].toDouble();
            double lon = bookingObj["hotelLongitude"].toDouble();

            booking = std::make_shared<HotelBooking>(id, price, fromDate, toDate, travelId,
                                                     bookingObj["hotel"].toString(),
                                                     bookingObj["town"].toString(),
                                                     bookingObj["roomType"].toString(),
                                                     Coordinate(lat, lon));
        }
        else if (type == "RentalCar") {
            double pickupLat = bookingObj["pickupLatitude"].toDouble();
            double pickupLon = bookingObj["pickupLongitude"].toDouble();
            double returnLat = bookingObj["returnLatitude"].toDouble();
            double returnLon = bookingObj["returnLongitude"].toDouble();

            booking = std::make_shared<RentalCarReservation>(id, price, fromDate, toDate, travelId,
                                                             bookingObj["company"].toString(),
                                                             bookingObj["pickupLocation"].toString(),
                                                             bookingObj["returnLocation"].toString(),
                                                             bookingObj["vehicleClass"].toString(),
                                                             Coordinate(pickupLat, pickupLon),
                                                             Coordinate(returnLat, returnLon));
        }
        else if (type == "Train") {
            double fromLat = bookingObj["fromStationLatitude"].toDouble();
            double fromLon = bookingObj["fromStationLongitude"].toDouble();
            double toLat = bookingObj["toStationLatitude"].toDouble();
            double toLon = bookingObj["toStationLongitude"].toDouble();
            QString ticketClass = bookingObj["ticketType"].toString();

            QVector<Coordinate> viaStations;
            QJsonArray viaArray = bookingObj["connectingStations"].toArray();
            for (const auto& viaVal : viaArray) {
                QJsonObject viaObj = viaVal.toObject();
                double lat = viaObj["latitude"].toDouble();
                double lon = viaObj["longitude"].toDouble();
                viaStations.append(Coordinate(lat, lon));
            }


            booking = std::make_shared<TrainTicket>(id, price, fromDate, toDate, travelId,
                                                    bookingObj["fromStation"].toString(),
                                                    bookingObj["toStation"].toString(),
                                                    bookingObj["departureTime"].toString(),
                                                    bookingObj["arrivalTime"].toString(),
                                                    bookingObj["ticketType"].toString(),
                                                    Coordinate(fromLat, fromLon),
                                                    Coordinate(toLat, toLon),
                                                    viaStations);
        }
        else {
            qDebug() << "Unbekannter Buchungstyp:" << type << "in Buchung" << i;
            continue;
        }

        if (booking) {
            if (bookingObj.contains("predecessor1")) {
                long pred1 = bookingObj["predecessor1"].toInt();
                booking->setPredecessor1(pred1);
            }
            if (bookingObj.contains("predecessor2")) {
                long pred2 = bookingObj["predecessor2"].toInt();
                booking->setPredecessor2(pred2);
            }
            allBookings.push_back(booking);
            travel->addBooking(booking);
            qDebug() << "Buchung hinzugefügt:" << id << type;
        }
    }

    qDebug() << "Gesamt Buchungen:" << allBookings.size();
    qDebug() << "Gesamt Kunden:" << allCustomers.size();
    qDebug() << "Gesamt Reisen:" << allTravels.size();

    generateStatistics();
    return true;
}

bool TravelAgency::readIataCodes(QString path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Fehler beim Öffnen der IATA-Codes: " << file.errorString();
        return false;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        qDebug() << "JSON Parse Fehler: " << parseError.errorString();
        return false;
    }

    QJsonArray airportsArray = doc.array();
    for (const QJsonValue &airportVal : airportsArray) {
        QJsonObject airportObj = airportVal.toObject();
        QString iata = airportObj["iata_code"].toString();
        if (iata.isEmpty()) continue;

        auto airport = std::make_shared<Airport>(
            airportObj["name"].toString(),
            airportObj["iso_country"].toString(),
            airportObj["municipality"].toString(),
            iata
            );
        airports[iata] = airport;
    }
    qDebug() << "Anzahl eingelesener Flughäfen:" << airports.size();
    return true;
}

bool TravelAgency::saveToJson(QString path) {
    QJsonArray bookingsArray;

    for (const auto& b : allBookings) {
        QJsonObject bookingObj;
        bookingObj["id"] = QString::number(b->getId());
        bookingObj["price"] = b->getPrice();
        bookingObj["fromDate"] = b->getFromDate().toString("yyyyMMdd");
        bookingObj["toDate"] = b->getToDate().toString("yyyyMMdd");
        bookingObj["travelId"] = static_cast<int>(b->getTravelId());

        auto travel = findTravel(b->getTravelId());
        auto customer = travel ? findCustomer(travel->getCustomerId()) : nullptr;
        if (customer) {
            bookingObj["customerId"] = static_cast<int>(customer->getId());
            QStringList names = customer->getName().split(" ");
            bookingObj["customerFirstName"] = names.value(0);
            bookingObj["customerLastName"] = names.value(1, "");
        }

        if (auto flight = std::dynamic_pointer_cast<FlightBooking>(b)) {
            bookingObj["type"] = "Flight";
            bookingObj["fromDest"] = flight->getFromDest();
            bookingObj["toDest"] = flight->getToDest();
            bookingObj["airline"] = flight->getAirline();
            bookingObj["bookingClass"] = flight->getBookingClass();
            bookingObj["fromDestLatitude"] = flight->getFromDestCoord().latitude;
            bookingObj["fromDestLongitude"] = flight->getFromDestCoord().longitude;
            bookingObj["toDestLatitude"] = flight->getToDestCoord().latitude;
            bookingObj["toDestLongitude"] = flight->getToDestCoord().longitude;
        }
        else if (auto hotel = std::dynamic_pointer_cast<HotelBooking>(b)) {
            bookingObj["type"] = "Hotel";
            bookingObj["hotel"] = hotel->getHotel();
            bookingObj["town"] = hotel->getTown();
            bookingObj["roomType"] = hotel->getRoomType();
            bookingObj["hotelLatitude"] = hotel->getHotelCoord().latitude;
            bookingObj["hotelLongitude"] = hotel->getHotelCoord().longitude;
        }
        else if (auto car = std::dynamic_pointer_cast<RentalCarReservation>(b)) {
            bookingObj["type"] = "RentalCar";
            bookingObj["pickupLocation"] = car->getPickupLocation();
            bookingObj["returnLocation"] = car->getReturnLocation();
            bookingObj["company"] = car->getCompany();
            bookingObj["vehicleClass"] = car->getVehicleClass();
            bookingObj["pickupLatitude"] = car->getPickupCoord().latitude;
            bookingObj["pickupLongitude"] = car->getPickupCoord().longitude;
            bookingObj["returnLatitude"] = car->getReturnCoord().latitude;
            bookingObj["returnLongitude"] = car->getReturnCoord().longitude;
        }
        else if (auto train = std::dynamic_pointer_cast<TrainTicket>(b)) {
            bookingObj["type"] = "Train";
            bookingObj["fromStation"] = train->getFromStation();
            bookingObj["toStation"] = train->getToStation();
            bookingObj["departureTime"] = train->getDepartureTime();
            bookingObj["arrivalTime"] = train->getArrivalTime();
            bookingObj["ticketType"] = train->getTicketClass(); // Nicht ticketClass!
            bookingObj["fromStationLatitude"] = train->getFromStationCoord().latitude;
            bookingObj["fromStationLongitude"] = train->getFromStationCoord().longitude;
            bookingObj["toStationLatitude"] = train->getToStationCoord().latitude;
            bookingObj["toStationLongitude"] = train->getToStationCoord().longitude;

            QJsonArray viaArray;
            for (const auto& via : train->getViaStations()) {
                QJsonObject viaObj;
                viaObj["lat"] = via.latitude;
                viaObj["lon"] = via.longitude;
                viaArray.append(viaObj);
            }
            bookingObj["viaStations"] = viaArray;
        }

        bookingsArray.append(bookingObj);
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(nullptr, "Fehler", "Datei konnte nicht gespeichert werden");
        return false;
    }

    file.write(QJsonDocument(bookingsArray).toJson());
    unsavedChanges = false;
    return true;
}

std::shared_ptr<Customer> TravelAgency::findCustomer(long id) const {
    for (const auto& c : allCustomers) {
        if (c->getId() == id) return c;
    }
    return nullptr;
}

std::shared_ptr<Travel> TravelAgency::findTravel(long id) const {
    for (const auto& t : allTravels) {
        if (t->getId() == id) return t;
    }
    return nullptr;
}

std::shared_ptr<Booking> TravelAgency::findBooking(long id) const {
    for (const auto& b : allBookings) {
        if (b->getId() == id) return b;
    }
    return nullptr;
}

std::shared_ptr<Airport> TravelAgency::getAirport(QString iataCode) {
    auto it = airports.find(iataCode);
    if (it != airports.end()) {
        return it->second;
    }
    return nullptr;
}

void TravelAgency::generateStatistics() const {
    int flights = 0, hotels = 0, cars = 0, trains = 0;
    double totalPrice = 0;

    for (const auto& b : allBookings) {
        totalPrice += b->getPrice();
        if (std::dynamic_pointer_cast<FlightBooking>(b)) flights++;
        else if (std::dynamic_pointer_cast<HotelBooking>(b)) hotels++;
        else if (std::dynamic_pointer_cast<RentalCarReservation>(b)) cars++;
        else if (std::dynamic_pointer_cast<TrainTicket>(b)) trains++;
    }

    // Spezifische Daten für Kunde 1 und Reise 17
    int travelsForCustomer1 = 0;
    int bookingsForTravel17 = 0;

    auto customer1 = findCustomer(1);
    if (customer1) {
        travelsForCustomer1 = customer1->getTravels().size();
    }

    auto travel17 = findTravel(17);
    if (travel17) {
        bookingsForTravel17 = travel17->getBookings().size();
    }

    QString message = QString("Es wurden %1 Flugreservierungen, %2 Hotelbuchungen, "
                              "%3 Mietwagenreservierungen und %4 Zugtickets im Gesamtwert von %5 € eingelesen.\n"
                              "Es wurden %6 Reisen und %7 Kunden angelegt.\n"
                              "Der Kunde mit der ID 1 hat %8 Reisen gebucht.\n"
                              "Zur Reise mit der ID 17 gehören %9 Buchungen.")
                          .arg(flights).arg(hotels).arg(cars).arg(trains)
                          .arg(totalPrice, 0, 'f', 2)
                          .arg(allTravels.size()).arg(allCustomers.size())
                          .arg(travelsForCustomer1).arg(bookingsForTravel17);

    QMessageBox::information(nullptr, "Statistik", message);
}

void TravelAgency::addCheckResult(const QString& errorType, const QString& description) {
    checkResults.append(qMakePair(errorType, description));
}
