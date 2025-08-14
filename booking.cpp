#include "booking.h"
#include <QMap>

// Booking Base Class
Booking::Booking(long id, double price, QDate fromDate, QDate toDate, long travelId)
    : id(id), price(price), fromDate(fromDate), toDate(toDate), travelId(travelId) {}

// FlightBooking
FlightBooking::FlightBooking(long id, double price, QDate fromDate, QDate toDate,
                             long travelId, QString fromDest, QString toDest,
                             QString airline, QString bookingClass,
                             Coordinate fromCoord, Coordinate toCoord)
    : Booking(id, price, fromDate, toDate, travelId),
    fromDest(fromDest), toDest(toDest), airline(airline), bookingClass(bookingClass),
    fromDestCoord(fromCoord), toDestCoord(toCoord) {}

QString FlightBooking::showDetails() const {
    QMap<QString, QString> classMap = {
        {"Y", "Economy"}, {"W", "Premium Economy"},
        {"J", "Business"}, {"F", "First"}
    };
    QString displayClass = classMap.value(bookingClass, bookingClass);

    return QString("Flugbuchung von %1 nach %2\n"
                   "Airline: %3\n"
                   "Klasse: %4\n"
                   "Preis: %.2f €\n"
                   "Reisedaten: %5 bis %6")
        .arg(fromDest).arg(toDest)
        .arg(airline).arg(displayClass)
        .arg(price)
        .arg(fromDate.toString("dd.MM.yyyy"))
        .arg(toDate.toString("dd.MM.yyyy"));
}

// HotelBooking
HotelBooking::HotelBooking(long id, double price, QDate fromDate, QDate toDate,
                           long travelId, QString hotel, QString town,
                           QString roomType, Coordinate coord)
    : Booking(id, price, fromDate, toDate, travelId),
    hotel(hotel), town(town), roomType(roomType), hotelCoord(coord) {}

QString HotelBooking::showDetails() const {
    QMap<QString, QString> roomMap = {
        {"EZ", "Einzelzimmer"}, {"DZ", "Doppelzimmer"},
        {"SU", "Suite"}, {"AP", "Appartment"}
    };
    QString displayRoom = roomMap.value(roomType, roomType);

    return QString("Hotelbuchung in %1\n"
                   "Hotel: %2\n"
                   "Zimmer: %3\n"
                   "Preis: %.2f €\n"
                   "Reisedaten: %4 bis %5")
        .arg(town).arg(hotel).arg(displayRoom)
        .arg(price)
        .arg(fromDate.toString("dd.MM.yyyy"))
        .arg(toDate.toString("dd.MM.yyyy"));
}

// RentalCarReservation
RentalCarReservation::RentalCarReservation(long id, double price, QDate fromDate, QDate toDate,
                                           long travelId, QString company, QString pickupLocation,
                                           QString returnLocation, QString vehicleClass,
                                           Coordinate pickupCoord, Coordinate returnCoord)
    : Booking(id, price, fromDate, toDate, travelId),
    company(company), pickupLocation(pickupLocation),
    returnLocation(returnLocation), vehicleClass(vehicleClass),
    pickupCoord(pickupCoord), returnCoord(returnCoord) {}

QString RentalCarReservation::showDetails() const {
    return QString("Mietwagenreservierung von %1\n"
                   "Firma: %2\n"
                   "Abholort: %3\n"
                   "Rückgabeort: %4\n"
                   "Fahrzeugklasse: %5\n"
                   "Preis: %.2f €\n"
                   "Reisedaten: %6 bis %7")
        .arg(company).arg(pickupLocation).arg(returnLocation)
        .arg(vehicleClass).arg(price)
        .arg(fromDate.toString("dd.MM.yyyy"))
        .arg(toDate.toString("dd.MM.yyyy"));
}

// TrainTicket
TrainTicket::TrainTicket(long id, double price, QDate fromDate, QDate toDate,
                         long travelId, QString fromStation, QString toStation,
                         QString departureTime, QString arrivalTime, QString ticketClass,
                         Coordinate fromCoord, Coordinate toCoord, const QVector<Coordinate> &via)
    : Booking(id, price, fromDate, toDate, travelId),
    fromStation(fromStation), toStation(toStation), departureTime(departureTime),
    arrivalTime(arrivalTime), ticketClass(ticketClass),
    fromStationCoord(fromCoord), toStationCoord(toCoord), viaStations(via) {}

QString TrainTicket::showDetails() const {
    QMap<QString, QString> classMap = {
        {"SSP1", "Supersparpreis 1. Klasse"}, {"SSP2", "Supersparpreis 2. Klasse"},
        {"SP1", "Sparpreis 1. Klasse"}, {"SP2", "Sparpreis 2. Klasse"},
        {"FP1", "Flexpreis 1. Klasse"}, {"FP2", "Flexpreis 2. Klasse"}
    };
    QString displayClass = classMap.value(ticketClass, ticketClass);

    return QString("Zugticket von %1 nach %2\n"
                   "Abfahrt: %3 um %4\n"
                   "Ankunft: %5 um %6\n"
                   "Klasse: %7\n"
                   "Preis: %.2f €\n"
                   "Reisedaten: %8 bis %9")
        .arg(fromStation).arg(toStation)
        .arg(fromDate.toString("dd.MM.yyyy")).arg(departureTime)
        .arg(toDate.toString("dd.MM.yyyy")).arg(arrivalTime)
        .arg(displayClass).arg(price)
        .arg(fromDate.toString("dd.MM.yyyy"))
        .arg(toDate.toString("dd.MM.yyyy"));
}
