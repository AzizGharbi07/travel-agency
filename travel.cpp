#include "travel.h"
#include <QJsonArray>
#include <QJsonObject>
#include "booking.h"
#include <queue>
Travel::Travel(long id, long customerId)
    : id(id), customerId(customerId) {}

void Travel::addBooking(std::shared_ptr<Booking> booking) {
    travelBookings.push_back(booking);
}

QDate Travel::getStartDate() const {
    if (travelBookings.empty()) return QDate();
    QDate earliest = travelBookings[0]->getFromDate();
    for (const auto& booking : travelBookings) {
        if (booking->getFromDate() < earliest) {
            earliest = booking->getFromDate();
        }
    }
    return earliest;
}

QDate Travel::getEndDate() const {
    if (travelBookings.empty()) return QDate();
    QDate latest = travelBookings[0]->getToDate();
    for (const auto& booking : travelBookings) {
        if (booking->getToDate() > latest) {
            latest = booking->getToDate();
        }
    }
    return latest;
}

QJsonObject Travel::getGeoJson() const {
    QJsonObject geojson;
    geojson["type"] = "FeatureCollection";
    QJsonArray features;

    for (const auto& booking : travelBookings) {
        if (auto flight = std::dynamic_pointer_cast<FlightBooking>(booking)) {
            QJsonObject feature;
            feature["type"] = "Feature";
            QJsonObject properties;
            properties["type"] = "Flight";
            properties["from"] = flight->getFromDest();
            properties["to"] = flight->getToDest();
            properties["airline"] = flight->getAirline();
            feature["properties"] = properties;

            QJsonObject geometry;
            geometry["type"] = "LineString";
            QJsonArray coords;
            QJsonArray from;
            from.append(flight->getFromDestCoord().longitude);
            from.append(flight->getFromDestCoord().latitude);
            QJsonArray to;
            to.append(flight->getToDestCoord().longitude);
            to.append(flight->getToDestCoord().latitude);
            coords.append(from);
            coords.append(to);
            geometry["coordinates"] = coords;
            feature["geometry"] = geometry;

            features.append(feature);
        }
        else if (auto hotel = std::dynamic_pointer_cast<HotelBooking>(booking)) {
            QJsonObject feature;
            feature["type"] = "Feature";
            QJsonObject properties;
            properties["type"] = "Hotel";
            properties["name"] = hotel->getHotel();
            feature["properties"] = properties;

            QJsonObject geometry;
            geometry["type"] = "Point";
            QJsonArray coords;
            coords.append(hotel->getHotelCoord().longitude);
            coords.append(hotel->getHotelCoord().latitude);
            geometry["coordinates"] = coords;
            feature["geometry"] = geometry;

            features.append(feature);
        }
        else if (auto car = std::dynamic_pointer_cast<RentalCarReservation>(booking)) {
            QJsonObject feature;
            feature["type"] = "Feature";
            QJsonObject properties;
            properties["type"] = "RentalCar";
            properties["company"] = car->getCompany();
            properties["pickup"] = car->getPickupLocation();
            properties["return"] = car->getReturnLocation();
            feature["properties"] = properties;

            if (car->getPickupCoord().latitude != car->getReturnCoord().latitude ||
                car->getPickupCoord().longitude != car->getReturnCoord().longitude) {
                QJsonObject geometry;
                geometry["type"] = "LineString";
                QJsonArray coords;
                QJsonArray pickup;
                pickup.append(car->getPickupCoord().longitude);
                pickup.append(car->getPickupCoord().latitude);
                QJsonArray ret;
                ret.append(car->getReturnCoord().longitude);
                ret.append(car->getReturnCoord().latitude);
                coords.append(pickup);
                coords.append(ret);
                geometry["coordinates"] = coords;
                feature["geometry"] = geometry;
            } else {
                QJsonObject geometry;
                geometry["type"] = "Point";
                QJsonArray coords;
                coords.append(car->getPickupCoord().longitude);
                coords.append(car->getPickupCoord().latitude);
                geometry["coordinates"] = coords;
                feature["geometry"] = geometry;
            }

            features.append(feature);
        }
        else if (auto train = std::dynamic_pointer_cast<TrainTicket>(booking)) {
            QJsonObject feature;
            feature["type"] = "Feature";
            QJsonObject properties;
            properties["type"] = "Train";
            properties["from"] = train->getFromStation();
            properties["to"] = train->getToStation();
            feature["properties"] = properties;

            QJsonObject geometry;
            geometry["type"] = "LineString";
            QJsonArray coords;
            QJsonArray from;
            from.append(train->getFromStationCoord().longitude);
            from.append(train->getFromStationCoord().latitude);
            coords.append(from);

            for (const auto& via : train->getViaStations()) {
                QJsonArray viaCoord;
                viaCoord.append(via.longitude);
                viaCoord.append(via.latitude);
                coords.append(viaCoord);
            }

            QJsonArray to;
            to.append(train->getToStationCoord().longitude);
            to.append(train->getToStationCoord().latitude);
            coords.append(to);

            geometry["coordinates"] = coords;
            feature["geometry"] = geometry;

            features.append(feature);
        }
    }

    geojson["features"] = features;
    return geojson;
}
std::shared_ptr<Booking> Travel::findBooking(long id) const {
    for (const auto& b : travelBookings) {
        if (b->getId() == id) return b;
    }
    return nullptr;
}

void Travel::buildGraph() {
    successorGraph.clear();
    bookingsMap.clear();

    for (const auto& booking : travelBookings) {
        long id = booking->getId();
        bookingsMap[id] = booking;
        successorGraph[id] = std::vector<long>();
    }

    for (const auto& booking : travelBookings) {
        long id = booking->getId();
        long pred1 = booking->getPredecessor1();
        long pred2 = booking->getPredecessor2();

        if (pred1 != -1 && bookingsMap.count(pred1)) {
            successorGraph[pred1].push_back(id);
        }
        if (pred2 != -1 && bookingsMap.count(pred2)) {
            successorGraph[pred2].push_back(id);
        }
    }
}

std::vector<long> Travel::topologicalSort() const {
    std::map<long, int> inDegree;
    for (const auto& node : successorGraph) {
        inDegree[node.first] = 0;
    }

    for (const auto& node : successorGraph) {
        for (long succ : node.second) {
            inDegree[succ]++;
        }
    }

    std::list<long> queue;
    for (const auto& node : inDegree) {
        if (node.second == 0) queue.push_back(node.first);
    }

    std::vector<long> topoOrder;
    while (!queue.empty()) {
        long u = queue.front();
        queue.pop_front();
        topoOrder.push_back(u);

        if (successorGraph.count(u)) {
            for (long v : successorGraph.at(u)) {
                inDegree[v]--;
                if (inDegree[v] == 0) queue.push_back(v);
            }
        }
    }

    if (topoOrder.size() != bookingsMap.size()) {
        return {};
    }
    return topoOrder;
}
