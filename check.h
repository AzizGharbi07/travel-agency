#ifndef CHECK_H
#define CHECK_H

#include <QObject>
#include <memory>
#include <QString>
#include "travelagency.h"

class Check : public QObject {
    Q_OBJECT
public:
    Check(std::shared_ptr<TravelAgency> travelAgency, QObject *parent = nullptr);
    bool operator()(QString& message);

    // Konfiguration
    void setCheckTravelsDisjunct(bool active) { checkTravelsDisjunctActive = active; }
    void setCheckMissingHotels(bool active) { checkMissingHotelsActive = active; }
    void setCheckOverlappingHotels(bool active) { checkOverlappingHotelsActive = active; }
    void setCheckOverlappingRentalCars(bool active) { checkOverlappingRentalCarsActive = active; }

private:
    std::shared_ptr<TravelAgency> travelAgency;
    void checkTravelsDisjunct();
    void checkNoMissingHotels();
    void checkNoOverlappingHotels();
    void checkNoOverlappingRentalCars();

    bool checkTravelsDisjunctActive = true;
    bool checkMissingHotelsActive = true;
    bool checkOverlappingHotelsActive = true;
    bool checkOverlappingRentalCarsActive = true;
};

#endif // CHECK_H
