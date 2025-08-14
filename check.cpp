#include "check.h"
#include "customer.h"
#include "travel.h"
#include <QDate>
Check::Check(std::shared_ptr<TravelAgency> travelAgency, QObject *parent)
    : QObject(parent), travelAgency(travelAgency) {}

bool Check::operator()(QString& message) {
    travelAgency->clearCheckResults();
    bool allOk = true;

    if (checkTravelsDisjunctActive) checkTravelsDisjunct();
    if (checkMissingHotelsActive) checkNoMissingHotels();
    if (checkOverlappingHotelsActive) checkNoOverlappingHotels();
    if (checkOverlappingRentalCarsActive) checkNoOverlappingRentalCars();
    // Überprüfen ob Probleme gefunden wurden
    allOk = travelAgency->getCheckResults().isEmpty();

    if (!allOk) {
        message = "Konsistenzprobleme gefunden";
    }
    return allOk;
}

void Check::checkTravelsDisjunct() {
    for (const auto& customer : travelAgency->getAllCustomers()) {
        const auto& travels = customer->getTravels();
        for (size_t i = 0; i < travels.size(); ++i) {
            for (size_t j = i + 1; j < travels.size(); ++j) {
                auto t1 = travels[i];
                auto t2 = travels[j];
                if (t1->getEndDate() >= t2->getStartDate() && t1->getStartDate() <= t2->getEndDate()) {
                    QString description = QString("Kunde %1 hat überlappende Reisen: %2 (%3 bis %4) und %5 (%6 bis %7)")
                                              .arg(customer->getId())
                                              .arg(t1->getId())
                                              .arg(t1->getStartDate().toString("dd.MM.yyyy"))
                                              .arg(t1->getEndDate().toString("dd.MM.yyyy"))
                                              .arg(t2->getId())
                                              .arg(t2->getStartDate().toString("dd.MM.yyyy"))
                                              .arg(t2->getEndDate().toString("dd.MM.yyyy"));

                    travelAgency->addCheckResult("🔁 Überlappende Reisen", description);
                }
            }
        }
    }
}
void Check::checkNoMissingHotels() {
    for (const auto& customer : travelAgency->getAllCustomers()) {
        for (const auto& travel : customer->getTravels()) {
            travel->buildGraph();
            auto sorted = travel->topologicalSort();

            if (sorted.empty()) {
                travelAgency->addCheckResult(
                    "🔄 Zyklische Abhängigkeiten",
                    QString("Reise %1: Zyklische Abhängigkeiten im Buchungsgraphen").arg(travel->getId())
                    );
                continue;
            }

            QDate lastEndDate;
            bool first = true;

            for (long id : sorted) {
                auto booking = travel->findBooking(id);
                if (auto hotel = std::dynamic_pointer_cast<HotelBooking>(booking)) {
                    if (first) {
                        lastEndDate = hotel->getToDate();
                        first = false;
                    } else {
                        if (hotel->getFromDate() != lastEndDate.addDays(1)) {
                            QString description = QString("Für Kunde %1 und Reise %2 fehlt eine Hotelbuchung zwischen %3 und %4")
                                                      .arg(customer->getId())
                                                      .arg(travel->getId())
                                                      .arg(lastEndDate.addDays(1).toString("dd.MM.yyyy"))
                                                      .arg(hotel->getFromDate().toString("dd.MM.yyyy"));

                            travelAgency->addCheckResult("🏨❌ Fehlende Hotelbuchung", description);
                        }
                        lastEndDate = hotel->getToDate();
                    }
                }
            }
        }
    }
}

void Check::checkNoOverlappingHotels() {
    for (const auto& customer : travelAgency->getAllCustomers()) {
        for (const auto& travel : customer->getTravels()) {
            std::vector<std::shared_ptr<HotelBooking>> hotels;

            for (const auto& booking : travel->getBookings()) {
                if (auto hotel = std::dynamic_pointer_cast<HotelBooking>(booking)) {
                    hotels.push_back(hotel);
                }
            }

            std::sort(hotels.begin(), hotels.end(),
                      [](const auto& a, const auto& b) {
                          return a->getFromDate() < b->getFromDate();
                      });

            for (size_t i = 1; i < hotels.size(); i++) {
                if (hotels[i]->getFromDate() <= hotels[i-1]->getToDate()) {
                    QString description = QString("Hotelbuchung für Kunde %1 und Reise %2 überlappt mit benachbarter Buchung vom %3 bis %4")
                                              .arg(customer->getId())
                                              .arg(travel->getId())
                                              .arg(hotels[i-1]->getFromDate().toString("dd.MM.yyyy"))
                                              .arg(hotels[i-1]->getToDate().toString("dd.MM.yyyy"));

                    travelAgency->addCheckResult("🏨⚠️ Überlappende Hotels", description);
                }
            }
        }
    }
}

void Check::checkNoOverlappingRentalCars() {
    for (const auto& customer : travelAgency->getAllCustomers()) {
        for (const auto& travel : customer->getTravels()) {
            std::vector<std::shared_ptr<RentalCarReservation>> cars;

            for (const auto& booking : travel->getBookings()) {
                if (auto car = std::dynamic_pointer_cast<RentalCarReservation>(booking)) {
                    cars.push_back(car);
                }
            }

            std::sort(cars.begin(), cars.end(),
                      [](const auto& a, const auto& b) {
                          return a->getFromDate() < b->getFromDate();
                      });

            for (size_t i = 1; i < cars.size(); i++) {
                if (cars[i]->getFromDate() <= cars[i-1]->getToDate()) {
                    QString description = QString("Mietwagenreservierung für Kunde %1 und Reise %2 überlappt mit benachbarter Buchung vom %3 bis %4")
                                              .arg(customer->getId())
                                              .arg(travel->getId())
                                              .arg(cars[i-1]->getFromDate().toString("dd.MM.yyyy"))
                                              .arg(cars[i-1]->getToDate().toString("dd.MM.yyyy"));

                    travelAgency->addCheckResult("🚗⚠️ Überlappende Mietwagen", description);
                }
            }
        }
    }
}
