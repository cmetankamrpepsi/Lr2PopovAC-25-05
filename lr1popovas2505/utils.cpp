#include "utils.hpp"
#include <fstream>
#include <filesystem>
#include <ctime>
#include <limits>
#include <stdexcept>

using namespace std;

static ofstream g_logFile;

bool initLogFile() {
    error_code error;
    filesystem::create_directories("logs", error);
    if (error) return false;
    time_t timeNow = time(nullptr);
    tm localTime;
    localtime_s(&localTime, &timeNow);
    char timeBuffer[64];
    strftime(timeBuffer, sizeof(timeBuffer), "%d_%m_%Y_%H_%M_%S", &localTime);
    g_logFile.open("logs/log_" + string(timeBuffer) + ".txt");
    return g_logFile.is_open();
}

string readInputLine() {
    string line;
    if (!getline(cin, line)) throw EndOfInput{};
    if (g_logFile.is_open()) {
        g_logFile << line << endl;
        if (!g_logFile) throw runtime_error("Не удалось записать ввод в журнал");
    }
    return line;
}

string get_string_Input(const string& prompt) {
    while (true) {
        cout << prompt;
        string str = readInputLine();
        if (!str.empty()) return str;
        cout << "Строка не может быть пустой.\n";
    }
}

std::set<int> inputIds(const std::set<int>& found, const std::string& objName) {
    cout << "Введите ID " << objName << " (0 — завершить ввод):\n";
    std::set<int> targets;

    while (true) {
        int id = readNumber<int>("ID: ", 0, numeric_limits<int>::max() - 1);
        if (id == 0) break;

        if (found.find(id) == found.end()) {
            cout << "ID " << id << " отсутствует в текущем списке!\n";
        } else if (!targets.insert(id).second) {
            cout << "ID " << id << " уже добавлен!\n";
        }
    }
    return targets;
}
