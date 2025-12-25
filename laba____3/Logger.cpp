#include "Logger.h"
#include <iostream>
#include <fstream>

void Logger::Log(const std::string& message) {
    std::ofstream file("log.txt", std::ios::app);

    if (file.is_open()) {
        file << message << std::endl;
    }
    else {
        std::cout << "Ошибка записи в лог!" << std::endl;
    }
}
