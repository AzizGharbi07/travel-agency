#ifndef TRAVELAGENCY_H
#define TRAVELAGENCY_H

#include <QObject>
#include <vector>
#include <map>
#include <memory>
#include "booking.h"
#include "customer.h"
#include "travel.h"
#include "airport.h"
#include <QStringList>
#include <QList>
#include <QPair>
class TravelAgency : public QObject {
    Q_OBJECT
public:
    TravelAgency(QObject *parent = nullptr);
    ~TravelAgency();

    bool readFile(QString path);
    bool readIataCodes(QString path);
    bool saveToJson(QString path);

    std::shared_ptr<Customer> findCustomer(long id) const;
    std::shared_ptr<Travel> findTravel(long id) const;
    std::shared_ptr<Booking> findBooking(long id) const;
    std::shared_ptr<Airport> getAirport(QString iataCode);

    void setModified() {
        unsavedChanges = true;
        emit dataModified();
    }

    void generateStatistics() const;
    const std::vector<std::shared_ptr<Customer>>& getAllCustomers() const { return allCustomers; }
    // Konsistenzprüfungen
    // Ergebnisse als Paare (Fehlertyp, Beschreibung) speichern
    void addCheckResult(const QString& errorType, const QString& description);
    const QList<QPair<QString, QString>>& getCheckResults() const { return checkResults; }
    void clearCheckResults() { checkResults.clear(); }

signals:
    void dataModified();

private:
    std::vector<std::shared_ptr<Booking>> allBookings;
    std::vector<std::shared_ptr<Customer>> allCustomers;
    std::vector<std::shared_ptr<Travel>> allTravels;
    std::map<QString, std::shared_ptr<Airport>> airports;
    bool unsavedChanges = false;
    QList<QPair<QString, QString>> checkResults;
};

#endif // TRAVELAGENCY_H
