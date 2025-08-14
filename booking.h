#ifndef BOOKING_H
#define BOOKING_H

#include <QString>
#include <QDate>
#include <QMap>
#include <QVector>

// Koordinaten-Struct
struct Coordinate {
    double latitude;
    double longitude;
    Coordinate(double lat = 0.0, double lon = 0.0) : latitude(lat), longitude(lon) {}
};

class Booking {
public:
    Booking(long id, double price, QDate fromDate, QDate toDate, long travelId);
    virtual ~Booking() = default;
    virtual QString showDetails() const = 0;

    long getId() const { return id; }
    double getPrice() const { return price; }
    QDate getFromDate() const { return fromDate; }
    QDate getToDate() const { return toDate; }
    long getTravelId() const { return travelId; }

    void setPrice(double newPrice) { price = newPrice; }
    void setFromDate(QDate newDate) { fromDate = newDate; }
    void setToDate(QDate newDate) { toDate = newDate; }
    // Predecessor IDs
    long getPredecessor1() const { return predecessor1; }
    long getPredecessor2() const { return predecessor2; }
    void setPredecessor1(long id) { predecessor1 = id; }
    void setPredecessor2(long id) { predecessor2 = id; }

protected:
    long id;
    double price;
    QDate fromDate;
    QDate toDate;
    long travelId;
    long predecessor1 = -1; // -1 = kein Vorgänger
    long predecessor2 = -1;
};

class FlightBooking : public Booking {
public:
    FlightBooking(long id, double price, QDate fromDate, QDate toDate,
                  long travelId, QString fromDest, QString toDest,
                  QString airline, QString bookingClass,
                  Coordinate fromCoord = Coordinate(), Coordinate toCoord = Coordinate());
    QString showDetails() const override;

    QString getFromDest() const { return fromDest; }
    QString getToDest() const { return toDest; }
    QString getAirline() const { return airline; }
    QString getBookingClass() const { return bookingClass; }
    Coordinate getFromDestCoord() const { return fromDestCoord; }
    Coordinate getToDestCoord() const { return toDestCoord; }

    void setFromDest(QString dest) { fromDest = dest; }
    void setToDest(QString dest) { toDest = dest; }
    void setAirline(QString air) { airline = air; }
    void setBookingClass(QString cls) { bookingClass = cls; }
    void setFromDestCoord(const Coordinate &coord) { fromDestCoord = coord; }
    void setToDestCoord(const Coordinate &coord) { toDestCoord = coord; }

private:
    QString fromDest;
    QString toDest;
    QString airline;
    QString bookingClass;
    Coordinate fromDestCoord;
    Coordinate toDestCoord;
};

class HotelBooking : public Booking {
public:
    HotelBooking(long id, double price, QDate fromDate, QDate toDate,
                 long travelId, QString hotel, QString town,
                 QString roomType, Coordinate coord = Coordinate());
    QString showDetails() const override;

    QString getHotel() const { return hotel; }
    QString getTown() const { return town; }
    QString getRoomType() const { return roomType; }
    Coordinate getHotelCoord() const { return hotelCoord; }

    void setHotel(QString h) { hotel = h; }
    void setTown(QString t) { town = t; }
    void setRoomType(QString rt) { roomType = rt; }
    void setHotelCoord(const Coordinate &coord) { hotelCoord = coord; }

private:
    QString hotel;
    QString town;
    QString roomType;
    Coordinate hotelCoord;
};

class RentalCarReservation : public Booking {
public:
    RentalCarReservation(long id, double price, QDate fromDate, QDate toDate,
                         long travelId, QString company, QString pickupLocation,
                         QString returnLocation, QString vehicleClass,
                         Coordinate pickupCoord = Coordinate(), Coordinate returnCoord = Coordinate());
    QString showDetails() const override;

    QString getCompany() const { return company; }
    QString getPickupLocation() const { return pickupLocation; }
    QString getReturnLocation() const { return returnLocation; }
    QString getVehicleClass() const { return vehicleClass; }
    Coordinate getPickupCoord() const { return pickupCoord; }
    Coordinate getReturnCoord() const { return returnCoord; }

    void setCompany(QString c) { company = c; }
    void setPickupLocation(QString pl) { pickupLocation = pl; }
    void setReturnLocation(QString rl) { returnLocation = rl; }
    void setVehicleClass(QString vc) { vehicleClass = vc; }
    void setPickupCoord(const Coordinate &coord) { pickupCoord = coord; }
    void setReturnCoord(const Coordinate &coord) { returnCoord = coord; }

private:
    QString company;
    QString pickupLocation;
    QString returnLocation;
    QString vehicleClass;
    Coordinate pickupCoord;
    Coordinate returnCoord;
};

class TrainTicket : public Booking {
public:
    TrainTicket(long id, double price, QDate fromDate, QDate toDate,
                long travelId, QString fromStation, QString toStation,
                QString departureTime, QString arrivalTime, QString ticketClass,
                Coordinate fromCoord = Coordinate(), Coordinate toCoord = Coordinate(),
                const QVector<Coordinate> &via = QVector<Coordinate>());
    QString showDetails() const override;

    QString getFromStation() const { return fromStation; }
    QString getToStation() const { return toStation; }
    QString getDepartureTime() const { return departureTime; }
    QString getArrivalTime() const { return arrivalTime; }
    QString getTicketClass() const { return ticketClass; }
    Coordinate getFromStationCoord() const { return fromStationCoord; }
    Coordinate getToStationCoord() const { return toStationCoord; }
    QVector<Coordinate> getViaStations() const { return viaStations; }

    void setFromStation(QString fs) { fromStation = fs; }
    void setToStation(QString ts) { toStation = ts; }
    void setDepartureTime(QString dt) { departureTime = dt; }
    void setArrivalTime(QString at) { arrivalTime = at; }
    void setTicketClass(QString tc) { ticketClass = tc; }
    void setFromStationCoord(const Coordinate &coord) { fromStationCoord = coord; }
    void setToStationCoord(const Coordinate &coord) { toStationCoord = coord; }
    void setViaStations(const QVector<Coordinate> &vias) { viaStations = vias; }

private:
    QString fromStation;
    QString toStation;
    QString departureTime;
    QString arrivalTime;
    QString ticketClass;
    Coordinate fromStationCoord;
    Coordinate toStationCoord;
    QVector<Coordinate> viaStations;
};

#endif // BOOKING_H
