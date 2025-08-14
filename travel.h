#ifndef TRAVEL_H
#define TRAVEL_H

#include <vector>
#include <QDate>
#include <memory>
#include <QJsonObject>
#include <map>
#include <list>
#include "booking.h"

class Travel {
public:
    Travel(long id, long customerId);
    void addBooking(std::shared_ptr<Booking> booking);

    long getId() const { return id; }
    long getCustomerId() const { return customerId; }
    const std::vector<std::shared_ptr<Booking>>& getBookings() const { return travelBookings; }

    QDate getStartDate() const;
    QDate getEndDate() const;
    QJsonObject getGeoJson() const;
    void buildGraph();
    std::vector<long> topologicalSort() const;
    std::shared_ptr<Booking> findBooking(long id) const;

private:
    long id;
    long customerId;
    std::vector<std::shared_ptr<Booking>> travelBookings;
    // Für Graphen
    std::map<long, std::vector<long>> successorGraph;
    std::map<long, std::shared_ptr<Booking>> bookingsMap;
};

#endif // TRAVEL_H
