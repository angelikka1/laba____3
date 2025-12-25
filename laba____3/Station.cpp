#include "Station.h"
#include "Utils.h"
#include "Logger.h"

#include <iostream>

void Station::Input() {
    name = ReadString("Enter station name: ");
    workshops = ReadInt("Number of workshops: ", 1, 1000);
    working = ReadInt("Working workshops: ", 0, workshops);
    rating = ReadInt("Station class: ", 1, 10);
    Logger::Log("Station added: " + name);
}

void Station::Print() const {
    std::cout << "ID: " << id
        << " | Station: " << name
        << " | workshops: " << workshops
        << " | working: " << working
        << " | class: " << rating << "\n";
}

void Station::StartWorkshop() {
    if (working < workshops) {
        working++;
        Logger::Log("Workshop started at station: " + name);
    }
}

void Station::StopWorkshop() {
    if (working > 0) {
        working--;
        Logger::Log("Workshop stopped at station: " + name);
    }
}

void Station::Save(std::ostream& os) const {
    os << id << "\n" << name << "\n" << workshops << "\n" << working << "\n" << rating << "\n";
}

void Station::Load(std::istream& is) {
    is >> id;
    is.ignore();
    std::getline(is, name);
    is >> workshops >> working >> rating;
    is.ignore();
}
