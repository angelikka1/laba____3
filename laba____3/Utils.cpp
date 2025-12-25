#include "Utils.h"
#include "Logger.h"

#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>
#include <string>

// Универсальный безопасный ввод целого числа из [minVal; maxVal].
// Запрещает любые буквы/символы/пробелы: "1й", "12abc", "-5", "", "  " и т.п.
int ReadInt(const std::string& prompt, int minVal, int maxVal) {
    std::string input;
    int value = 0;

    for (;;) {
        std::cout << prompt;

        if (!std::getline(std::cin, input)) {
            std::cin.clear();
            std::cout << "oshibka vvoda povtorite.\n";
            continue;
        }

        // trim
        while (!input.empty() && (input.back() == ' ' || input.back() == '\t')) input.pop_back();
        size_t pos = 0;
        while (pos < input.size() && (input[pos] == ' ' || input[pos] == '\t')) ++pos;
        if (pos > 0) input.erase(0, pos);

        const bool only_digits = !input.empty() &&
            std::all_of(input.begin(), input.end(), [](unsigned char c) { return std::isdigit(c) != 0; });

        if (!only_digits) {
            std::cout << "oshibka! vvedi chislo bez bukv i lishnux simvolov.\n";
            Logger::Log("Input number error: not digits: '" + input + "'");
            continue;
        }

        try {
            value = std::stoi(input);
        }
        catch (...) {
            std::cout << "Ошибка преобразования. Попробуйте ещё раз.\n";
            Logger::Log("Input number error: stoi failed for '" + input + "'");
            continue;
        }

        if (value < minVal || value > maxVal) {
            std::cout << "Число вне диапазона [" << minVal << " .. " << maxVal << "]. Повторите ввод.\n";
            Logger::Log("Input number out of range: " + std::to_string(value));
            continue;
        }

        Logger::Log("Input number: " + std::to_string(value));
        return value;
    }
}

// Да/Нет: поддерживаем y/n и русские д/н.
bool ReadYesNo(const std::string& prompt) {
    for (;;) {
        std::cout << prompt << " (y/n, д/н): ";

        std::string s;
        if (!std::getline(std::cin, s)) {
            std::cin.clear();
            std::cout << "Ошибка ввода. Повторите.\n";
            continue;
        }

        // trim
        while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.pop_back();
        size_t pos = 0;
        while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t')) ++pos;
        if (pos > 0) s.erase(0, pos);

        std::string s_lower = s;
        for (char& c : s_lower) if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');

        if (s_lower == "y" || s_lower == "yes" || s == "д" || s == "да") return true;
        if (s_lower == "n" || s_lower == "no" || s == "н" || s == "нет") return false;

        std::cout << "Введите 'y'/'n' или 'д'/'н'.\n";
    }
}

// Безопасный ввод строки.
std::string ReadString(const std::string& prompt) {
    std::cout << prompt;

    std::string s;
    std::getline(std::cin >> std::ws, s);

    Logger::Log("Input string: " + s);
    return s;
}
