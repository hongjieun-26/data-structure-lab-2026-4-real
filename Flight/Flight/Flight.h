#pragma once
#include <QString>
#include <vector>

struct Flight {
    QString flightNumber;
    QString destination;
    int price;
    QString duration;
};

struct CityNode {
    QString cityName;
    std::vector<Flight> flights;
};