#include "Pipe.h"
#include "Utils.h"
#include "Logger.h"

#include <iostream>

static bool IsAllowedDiameter(int d) {
    return d == 500 || d == 700 || d == 1000 || d == 1400;
}

void Pipe::Input() {
    name = ReadString("Enter pipe name: ");
    lengthKm = ReadInt("Length (km): ", 1, 10000);

    // В этой лабе можно вводить любой диаметр при ручном добавлении,
    // но для соединения в сеть ограничиваемся 500/700/1000/1400.
    diameter = ReadInt("Diameter (mm): ", 100, 5000);

    inRepair = ReadYesNo("Under repair?");
    connected = false;
    csIn = csOut = 0;

    Logger::Log("Pipe added: " + name);
}

void Pipe::InputWithDiameter(int d) {
    diameter = d;
    name = ReadString("Enter pipe name (auto-created): ");
    lengthKm = ReadInt("Length (km): ", 1, 10000);
    inRepair = false; // по умолчанию новая труба рабочая
    connected = false;
    csIn = csOut = 0;

    Logger::Log("Pipe auto-created: " + name + " (d=" + std::to_string(diameter) + ")");
}

void Pipe::Print() const {
    std::cout << "ID: " << id
        << " | Pipe: " << name
        << " | length: " << lengthKm << " km"
        << " | diameter: " << diameter << " mm"
        << " | repair: " << (inRepair ? "Yes" : "No");

    if (connected) {
        std::cout << " | CONNECTED: CS " << csIn << " -> CS " << csOut;
    }
    else {
        std::cout << " | FREE";
    }
    std::cout << "\n";
}

void Pipe::ToggleRepair() {
    inRepair = !inRepair;
    Logger::Log("Repair status changed for pipe: " + name);
}

void Pipe::Connect(int inId, int outId) {
    connected = true;
    csIn = inId;
    csOut = outId;
    Logger::Log("Pipe connected (ID=" + std::to_string(id) + "): " + std::to_string(csIn) + " -> " + std::to_string(csOut));
}

void Pipe::Disconnect() {
    connected = false;
    csIn = csOut = 0;
    Logger::Log("Pipe disconnected (ID=" + std::to_string(id) + ")");
}

void Pipe::Save(std::ostream& os) const {
    // формат:
    // id, name, length, diameter, inRepair, connected, csIn, csOut
    os << id << "\n"
        << name << "\n"
        << lengthKm << "\n"
        << diameter << "\n"
        << inRepair << "\n"
        << connected << "\n"
        << csIn << "\n"
        << csOut << "\n";
}

void Pipe::Load(std::istream& is) {
    is >> id;
    is.ignore();
    std::getline(is, name);
    is >> lengthKm;
    is >> diameter;
    is >> inRepair;
    is >> connected;
    is >> csIn;
    is >> csOut;
    is.ignore();
}
