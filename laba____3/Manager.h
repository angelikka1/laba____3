#pragma once
#include <vector>
#include <string>
#include "Pipe.h"
#include "Station.h"

class Manager {
private:
    int nextPipeId = 1;
    int nextStationId = 1;

    Station* FindStation(int id);
    const Station* FindStation(int id) const;

    Pipe* FindPipe(int id);
    const Pipe* FindPipe(int id) const;

    Pipe* FindFreePipeByDiameter(int diameter);

public:
    std::vector<Pipe> pipes;
    std::vector<Station> stations;

    void AddPipe();
    void AddStation();
    void ShowAll() const;

    void EditPipe();
    void EditStation();

    void DeletePipe();
    void DeleteStation();

    // --- network ---
    void ConnectCS();          // соединить КС трубой
    void ShowNetwork() const;  // показать соединения
    void TopologicalSort() const;

    void SaveToFile(const std::string& filename);
    void LoadFromFile(const std::string& filename);
};
