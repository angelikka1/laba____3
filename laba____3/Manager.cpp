#include "Manager.h"
#include "Utils.h"
#include "Logger.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <unordered_map>
#include <queue>
#include <set>

static bool IsAllowedDiameter(int d) {
    return d == 500 || d == 700 || d == 1000 || d == 1400;
}

Station* Manager::FindStation(int id) {
    auto it = std::find_if(stations.begin(), stations.end(),
        [id](const Station& s) { return s.id == id; });
    return (it == stations.end()) ? nullptr : &(*it);
}

const Station* Manager::FindStation(int id) const {
    auto it = std::find_if(stations.begin(), stations.end(),
        [id](const Station& s) { return s.id == id; });
    return (it == stations.end()) ? nullptr : &(*it);
}

Pipe* Manager::FindPipe(int id) {
    auto it = std::find_if(pipes.begin(), pipes.end(),
        [id](const Pipe& p) { return p.id == id; });
    return (it == pipes.end()) ? nullptr : &(*it);
}

const Pipe* Manager::FindPipe(int id) const {
    auto it = std::find_if(pipes.begin(), pipes.end(),
        [id](const Pipe& p) { return p.id == id; });
    return (it == pipes.end()) ? nullptr : &(*it);
}

Pipe* Manager::FindFreePipeByDiameter(int diameter) {
    auto it = std::find_if(pipes.begin(), pipes.end(),
        [diameter](const Pipe& p) { return p.diameter == diameter && p.CanBeUsed(); });
    return (it == pipes.end()) ? nullptr : &(*it);
}

// === Добавить трубу ===
void Manager::AddPipe() {
    Pipe p;
    p.id = nextPipeId++;
    p.Input();
    pipes.push_back(p);

    Logger::Log("Pipe added (ID=" + std::to_string(p.id) + ")");
}

// === Добавить станцию ===
void Manager::AddStation() {
    Station s;
    s.id = nextStationId++;
    s.Input();
    stations.push_back(s);

    Logger::Log("Station added (ID=" + std::to_string(s.id) + ")");
}

// === Показать всё ===
void Manager::ShowAll() const {
    std::cout << "\n=== PIPES ===\n";
    if (pipes.empty()) std::cout << "net trub.\n";
    for (const auto& p : pipes) p.Print();

    std::cout << "\n=== COMPRESSOR STATIONS ===\n";
    if (stations.empty()) std::cout << "net stanci.\n";
    for (const auto& s : stations) s.Print();
}

// === Редактировать трубу ===
void Manager::EditPipe() {
    if (pipes.empty()) {
        std::cout << "net trubi.\n";
        return;
    }

    int id = ReadInt("ID trubi: ", 1, 1'000'000);

    Pipe* p = FindPipe(id);
    if (!p) {
        std::cout << "truba ne naidena.\n";
        return;
    }

    p->ToggleRepair();
    std::cout << "statys remonta izmenen.\n";

    Logger::Log("Pipe repair toggled (ID=" + std::to_string(id) + ")");
}

// === Редактировать станцию ===
void Manager::EditStation() {
    if (stations.empty()) {
        std::cout << "net stanci.\n";
        return;
    }

    int id = ReadInt("ID stanci: ", 1, 1'000'000);

    Station* s = FindStation(id);
    if (!s) {
        std::cout << "stanci ne nidena.\n";
        return;
    }

    int choice = ReadInt("1. zapystit sex\n2. ostanovit sex\nВыбор: ", 1, 2);

    if (choice == 1) s->StartWorkshop();
    else s->StopWorkshop();

    Logger::Log("Station workshop edited (ID=" + std::to_string(id) + ")");
}

// === Удалить трубу ===
void Manager::DeletePipe() {
    if (pipes.empty()) {
        std::cout << "net trubi.\n";
        return;
    }

    int id = ReadInt("ID truba ydalena: ", 1, 1'000'000);

    auto it = std::remove_if(pipes.begin(), pipes.end(),
        [id](const Pipe& p) { return p.id == id; });

    if (it == pipes.end()) {
        std::cout << "truba nenaidena.\n";
        return;
    }

    pipes.erase(it, pipes.end());
    std::cout << "ydaleno.\n";

    Logger::Log("Pipe deleted (ID=" + std::to_string(id) + ")");
}

// === Удалить станцию ===
void Manager::DeleteStation() {
    if (stations.empty()) {
        std::cout << "net stancii.\n";
        return;
    }

    int id = ReadInt("ID stancii dli ydalenii: ", 1, 1'000'000);

    auto it = std::remove_if(stations.begin(), stations.end(),
        [id](const Station& s) { return s.id == id; });

    if (it == stations.end()) {
        std::cout << "stanci ne naidena.\n";
        return;
    }

    // Если удаляем КС — освобождаем все трубы, которые были к ней подключены
    for (auto& p : pipes) {
        if (p.connected && (p.csIn == id || p.csOut == id)) {
            p.Disconnect();
        }
    }

    stations.erase(it, stations.end());
    std::cout << "deleted.\n";

    Logger::Log("Station deleted (ID=" + std::to_string(id) + ")");
}

// === Соединить КС трубой ===
void Manager::ConnectCS() {
    if (stations.size() < 2) {
        std::cout << "Нужно минимум 2 КС.\n";
        return;
    }

    int inId = ReadInt("Введите id КС входа: ", 1, 1'000'000);
    int outId = ReadInt("Введите id КС выхода: ", 1, 1'000'000);

    if (inId == outId) {
        std::cout << "Нельзя соединять КС саму с собой.\n";
        return;
    }

    if (!FindStation(inId) || !FindStation(outId)) {
        std::cout << "Одна из КС не найдена.\n";
        return;
    }

    std::cout << "Доступные диаметры: 500, 700, 1000, 1400\n";
    int d = ReadInt("Введите диаметр трубы: ", 500, 1400);
    if (!IsAllowedDiameter(d)) {
        std::cout << "Диаметр должен быть 500/700/1000/1400.\n";
        return;
    }

    Pipe* pipe = FindFreePipeByDiameter(d);

    if (!pipe) {
        std::cout << "Свободной трубы диаметра " << d << " нет. Создаём новую.\n";
        Pipe newPipe;
        newPipe.id = nextPipeId++;
        newPipe.InputWithDiameter(d);
        pipes.push_back(newPipe);
        pipe = &pipes.back();
    }

    pipe->Connect(inId, outId);
    std::cout << "Соединение создано: CS " << inId << " -> CS " << outId
        << " (pipe ID=" << pipe->id << ", d=" << pipe->diameter << ")\n";

    Logger::Log("CS connected: " + std::to_string(inId) + " -> " + std::to_string(outId) +
        " by pipe ID=" + std::to_string(pipe->id));
}

// === Показать сеть ===
void Manager::ShowNetwork() const {
    std::cout << "\n=== GAS NETWORK (edges) ===\n";
    bool any = false;
    for (const auto& p : pipes) {
        if (p.connected) {
            any = true;
            std::cout << "CS " << p.csIn << " -> CS " << p.csOut
                << " (pipe ID=" << p.id << ", d=" << p.diameter
                << (p.inRepair ? ", REPAIR" : "") << ")\n";
        }
    }
    if (!any) std::cout << "Соединений нет.\n";
}

// === Топологическая сортировка ===
void Manager::TopologicalSort() const {
    // Собираем список вершин (КС)
    if (stations.empty()) {
        std::cout << "Нет КС.\n";
        return;
    }

    std::unordered_map<int, int> indeg;
    std::unordered_map<int, std::vector<int>> adj;

    for (const auto& s : stations) {
        indeg[s.id] = 0;
        adj[s.id] = {};
    }

    // Рёбра — подключенные трубы.
    for (const auto& p : pipes) {
        if (!p.connected) continue;
        if (indeg.find(p.csIn) == indeg.end()) continue;
        if (indeg.find(p.csOut) == indeg.end()) continue;
        adj[p.csIn].push_back(p.csOut);
        indeg[p.csOut]++;
    }

    // Kahn
    std::queue<int> q;
    for (const auto& kv : indeg) {
        if (kv.second == 0) q.push(kv.first);
    }

    std::vector<int> order;
    while (!q.empty()) {
        int v = q.front(); q.pop();
        order.push_back(v);
        for (int to : adj[v]) {
            if (--indeg[to] == 0) q.push(to);
        }
    }

    if (order.size() != stations.size()) {
        std::cout << "Топологическая сортировка невозможна: в графе есть цикл.\n";
        return;
    }

    std::cout << "Топологический порядок КС:\n";
    for (size_t i = 0; i < order.size(); ++i) {
        std::cout << order[i] << (i + 1 == order.size() ? "\n" : " -> ");
    }
}

// === Сохранить в файл ===
void Manager::SaveToFile(const std::string& filename) {
    std::ofstream f(filename);
    if (!f) {
        std::cout << "oshibka cozdaniy faila.\n";
        return;
    }

    // трубы
    f << pipes.size() << "\n";
    for (const auto& p : pipes) p.Save(f);

    // станции
    f << stations.size() << "\n";
    for (const auto& s : stations) s.Save(f);

    std::cout << "Saved to file: " << filename << "\n";
    Logger::Log("Saved to file: " + filename);
}

// === Загрузить из файла ===
void Manager::LoadFromFile(const std::string& filename) {
    std::ifstream f(filename);
    if (!f) {
        std::cout << "oshibka chteni faila.\n";
        return;
    }

    pipes.clear();
    stations.clear();

    size_t n;

    // трубы
    f >> n;
    f.ignore();
    for (size_t i = 0; i < n; i++) {
        Pipe p;
        p.Load(f);
        pipes.push_back(p);
        if (p.id >= nextPipeId) nextPipeId = p.id + 1;
    }

    // станции
    f >> n;
    f.ignore();
    for (size_t i = 0; i < n; i++) {
        Station s;
        s.Load(f);
        stations.push_back(s);
        if (s.id >= nextStationId) nextStationId = s.id + 1;
    }

    std::cout << "Loaded from file: " << filename << "\n";
    Logger::Log("Loaded from file: " + filename);
}
