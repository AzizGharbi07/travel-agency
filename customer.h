#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <vector>
#include <QString>
#include <memory>
#include "travel.h"

class Customer {
public:
    Customer(long id, QString name);

    void addTravel(std::shared_ptr<Travel> travel);

    long getId() const { return id; }
    QString getName() const { return name; }
    const std::vector<std::shared_ptr<Travel>>& getTravels() const { return travelList; }

private:
    long id;
    QString name;
    std::vector<std::shared_ptr<Travel>> travelList;
};

#endif // CUSTOMER_H
