#include "customer.h"

Customer::Customer(long id, QString name)
    : id(id), name(name) {}

void Customer::addTravel(std::shared_ptr<Travel> travel) {
    travelList.push_back(travel);
}
