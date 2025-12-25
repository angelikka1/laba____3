#define NOMINMAX
#include <windows.h>
#include <iostream>
#include "Manager.h"
#include "Logger.h"
#include "Utils.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Logger::Log("Program started");
    Manager manager;

    while (true) {
        std::cout << "\n=== Main Menu ===\n"
            << "1. Add pipe\n"
            << "2. Add compressor station\n"
            << "3. View all objects\n"
            << "4. Edit pipe\n"
            << "5. Edit compressor station\n"
            << "6. Save to file\n"
            << "7. Load from file\n"
            << "8. Delete pipe\n"
            << "9. Delete compressor station\n"
            << "10. Connect stations with pipe (add to network)\n"
            << "11. Show gas transmission network\n"
            << "12. Topological sort of graph\n"
            << "0. Exit\n";

        int choice = ReadInt("Your choice: ", 0, 12);
        std::string filename;

        switch (choice) {
        case 1:
            manager.AddPipe();
            break;
        case 2:
            manager.AddStation();
            break;
        case 3:
            manager.ShowAll();
            break;
        case 4:
            manager.EditPipe();
            break;
        case 5:
            manager.EditStation();
            break;
        case 6:
            filename = ReadString("Filename: ");
            manager.SaveToFile(filename);
            break;
        case 7:
            filename = ReadString("Filename: ");
            manager.LoadFromFile(filename);
            break;
        case 8:
            manager.DeletePipe();
            break;
        case 9:
            manager.DeleteStation();
            break;
        case 10:
            manager.ConnectCS();
            break;
        case 11:
            manager.ShowNetwork();
            break;
        case 12:
            manager.TopologicalSort();
            break;
        case 0:
            Logger::Log("Program finished");
            std::cout << "Goodbye!\n";
            return 0;
        default:
            std::cout << "Invalid choice. Please try again.\n";
            break;
        }
    }
}