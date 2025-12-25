#pragma once
#include <string>
#include <iostream>

class Pipe {
public:
    int id = 0;
    std::string name;
    double lengthKm = 0.0;
    int diameter = 0;
    bool inRepair = false;

    // --- network fields ---
    bool connected = false;
    int csIn = 0;   // id КС входа
    int csOut = 0;  // id КС выхода

    void Input();                  // обычное создание трубы
    void InputWithDiameter(int d); // создание трубы с фиксированным диаметром (для автосоздания при соединении)
    void Print() const;

    void ToggleRepair();

    bool IsFree() const { return !connected; }
    bool CanBeUsed() const { return !inRepair && !connected; }

    void Connect(int inId, int outId);
    void Disconnect();

    void Save(std::ostream& os) const;
    void Load(std::istream& is);
};
