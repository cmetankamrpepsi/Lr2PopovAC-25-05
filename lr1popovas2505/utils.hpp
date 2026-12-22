#pragma once
#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <set>

struct EndOfInput {};

bool initLogFile();

std::string readInputLine();

template<typename T>
T readNumber(const std::string& prompt, T minimum, T maximum) {
    while (true) {
        std::cout << prompt << std::endl;
        std::string line = readInputLine();
        std::replace(line.begin(), line.end(), ',', '.');
        std::stringstream input(line);
        T value;
        char extra;
        if (input >> value && !(input >> extra) && value >= minimum && value <= maximum)
            return value;
        std::cout << "Ошибка. Введите число от " << minimum << " до " << maximum << ".\n";
    }
}

std::string get_string_Input(const std::string& prompt);

std::set<int> inputIds(const std::set<int>& found, const std::string& objName);
