#include "airport.h"

Airport::Airport(QString name, QString isoCountry, QString municipality, QString iataCode)
    : name(name), isoCountry(isoCountry), municipality(municipality), iataCode(iataCode) {}

QString Airport::getName() const { return name; }
QString Airport::getIsoCountry() const { return isoCountry; }
QString Airport::getMunicipality() const { return municipality; }
QString Airport::getIataCode() const { return iataCode; }
