#ifndef AIRPORT_H
#define AIRPORT_H

#include <QString>
#include <memory>

class Airport {
public:
    Airport(QString name, QString isoCountry, QString municipality, QString iataCode);
    QString getName() const;
    QString getIsoCountry() const;
    QString getMunicipality() const;
    QString getIataCode() const;

private:
    QString name;
    QString isoCountry;
    QString municipality;
    QString iataCode;
};

#endif // AIRPORT_H
