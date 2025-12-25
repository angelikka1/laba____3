#pragma once
#include <string>
#include <iostream>

class Station {
public:
    int id = 0;
    std::string name;
    int workshops = 0;
    int working = 0;
    int rating = 0;

    void Input();
    void Print() const;
    void StartWorkshop();
    void StopWorkshop();

    void Save(std::ostream& os) const;
    void Load(std::istream& is);
};
