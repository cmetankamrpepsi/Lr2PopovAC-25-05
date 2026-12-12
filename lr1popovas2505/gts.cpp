#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include "gts.hpp"
#include "gts.tpp"
#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>

using namespace std;

void GTS::addPipe(const Pipe& pipe) {
    if (pipes.emplace(pipe.getId(), pipe).second)
        cout << "Добавлена. ID: " << pipe.getId() << '\n';
    else
        cout << "Труба с таким ID уже существует\n";
}

void GTS::addCS(const CS& station) {
    if (stations.emplace(station.getId(), station).second)
        cout << "Добавлена. ID: " << station.getId() << '\n';
    else
        cout << "КС с таким ID уже существует\n";
}

void GTS::printAll() const {
    cout << "\nТРУБЫ\n";
    if (pipes.empty()) cout << "Нет труб\n";
    else for (const auto& [id, p] : pipes) printPipe(p);

    cout << "\nКС\n";
    if (stations.empty()) cout << "Нет КС\n";
    else for (const auto& [id, c] : stations) printCS(c);
}

static wstring toWideString(const string& text) {
    int byteCount = static_cast<int>(text.size());
    int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), byteCount, nullptr, 0);
    if (length == 0) return {};
    wstring result(length, L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), byteCount, result.data(), length);
    return result;
}

bool containsIgnoreCase(const string& str, const string& substr) {
    if (substr.empty()) return true;
    const wstring text = toWideString(str);
    const wstring query = toWideString(substr);
    if (query.empty() || query.size() > text.size()) return false;

    int length = static_cast<int>(query.size());
    for (size_t offset = 0; offset <= text.size() - query.size(); ++offset) {
        if (CompareStringOrdinal(text.data() + offset, length, query.data(), length, TRUE) == CSTR_EQUAL)
            return true;
    }
    return false;
}

struct Range {
    double minimum;
    double maximum;
};

static bool checkPipeName(const Pipe& pipe, const string& name) {
    return containsIgnoreCase(pipe.getKilometerMark(), name);
}

static bool checkRepair(const Pipe& pipe, const bool& inRepair) {
    return pipe.isInRepair() == inRepair;
}

static bool checkLength(const Pipe& pipe, const Range& range) {
    return pipe.getLength() >= range.minimum && pipe.getLength() <= range.maximum;
}

static bool checkDiameter(const Pipe& pipe, const int& diameter) {
    return pipe.getDiameter() == diameter;
}

static bool checkStationName(const CS& station, const string& name) {
    return containsIgnoreCase(station.getName(), name);
}

static bool checkUnusedPercentage(const CS& station, const Range& range) {
    double percent = station.getUnusedPercentage();
    return percent >= range.minimum && percent <= range.maximum;
}

static bool checkStationClass(const CS& station, const int& stationClass) {
    return station.getStationClass() == stationClass;
}

set<int> GTS::searchPipes() {
    if (pipes.empty()) {
        cout << "Список труб пуст!\n";
        return {};
    }

    cout << "\nФильтр поиска труб:\n";
    cout << "1. По названию\n";
    cout << "2. По признаку 'в ремонте'\n";
    cout << "3. По длине (диапазон)\n";
    cout << "4. По диаметру\n";
    int filter = get_int_Input("Выберите вариант: ", 1, 4);

    switch (filter) {
    case 1: {
        string name = get_string_Input("Введите название (или часть): ");
        return findByFilter(pipes, checkPipeName, name);
    }
    case 2: {
        int rep = get_int_Input("Искать трубы:\n1. В ремонте\n2. В работе\nВыбор: ", 1, 2);
        bool targetRepair = (rep == 1);
        return findByFilter(pipes, checkRepair, targetRepair);
    }
    case 3: {
        double minLen = get_double_Input("Минимальная длина: ", 0, 100000);
        double maxLen = get_double_Input("Максимальная длина: ", minLen, 100000);
        return findByFilter(pipes, checkLength, Range{minLen, maxLen});
    }
    case 4: {
        int d = get_int_Input("Диаметр: ", 1, 100000);
        return findByFilter(pipes, checkDiameter, d);
    }
    }
    return {};
}

set<int> GTS::searchCS() {
    if (stations.empty()) {
        cout << "Список КС пуст!\n";
        return {};
    }

    cout << "\nФильтр поиска КС:\n";
    cout << "1. По названию\n";
    cout << "2. По проценту незадействованных цехов (диапазон)\n";
    cout << "3. По классу станции\n";
    int filter = get_int_Input("Выберите вариант: ", 1, 3);

    switch (filter) {
    case 1: {
        string name = get_string_Input("Введите название (или часть): ");
        return findByFilter(stations, checkStationName, name);
    }
    case 2: {
        double minPct = get_double_Input("Нижняя граница процента (0..100): ", 0, 100);
        double maxPct = get_double_Input("Верхняя граница процента: ", minPct, 100);
        return findByFilter(stations, checkUnusedPercentage, Range{minPct, maxPct});
    }
    case 3: {
        int cls = get_int_Input("Класс станции (1-3): ", 1, 3);
        return findByFilter(stations, checkStationClass, cls);
    }
    }
    return {};
}

void GTS::redactPipes(set<int>& targets) {
    cout << "\nОперация для выбранных труб:\n";
    cout << "1. Изменить название (добавить префикс)\n";
    cout << "2. Изменить длину\n";
    cout << "3. Изменить диаметр\n";
    cout << "4. Изменить статус ремонта\n";
    int op = get_int_Input("Выбор операции: ", 1, 4);

    switch (op) {
    case 1: {
        string prefix = get_string_Input("Префикс для названия: ");
        for (int id : targets) {
            auto it = pipes.find(id);
            if (it != pipes.end())
                it->second.setKilometerMark(prefix + it->second.getKilometerMark());
        }
        cout << "Обновлено труб: " << targets.size() << '\n';
        break;
    }
    case 2: {
        double len = get_double_Input("Новая длина: ", 0.000001, 100000);
        for (int id : targets) {
            auto it = pipes.find(id);
            if (it != pipes.end()) it->second.setLength(len);
        }
        cout << "Обновлено труб: " << targets.size() << '\n';
        break;
    }
    case 3: {
        int d = get_int_Input("Новый диаметр: ", 1, 100000);
        for (int id : targets) {
            auto it = pipes.find(id);
            if (it != pipes.end()) it->second.setDiameter(d);
        }
        cout << "Обновлено труб: " << targets.size() << '\n';
        break;
    }
    case 4: {
        int r = get_int_Input("Новый статус (1 - В ремонте, 0 - В работе): ", 0, 1);
        for (int id : targets) {
            auto it = pipes.find(id);
            if (it != pipes.end()) it->second.setInRepair(r == 1);
        }
        cout << "Обновлено труб: " << targets.size() << '\n';
        break;
    }
    }
}

void GTS::redactCS(set<int>& targets) {
    cout << "\nОперация для выбранных КС:\n";
    cout << "1. Изменить название (добавить префикс)\n";
    cout << "2. Изменить общее количество цехов\n";
    cout << "3. Изменить количество работающих цехов\n";
    cout << "4. Изменить класс станции\n";
    int op = get_int_Input("Выбор операции: ", 1, 4);

    switch (op) {
    case 1: {
        string prefix = get_string_Input("Префикс для названия: ");
        for (int id : targets) {
            auto it = stations.find(id);
            if (it != stations.end())
                it->second.setName(prefix + it->second.getName());
        }
        cout << "Обновлено КС: " << targets.size() << '\n';
        break;
    }
    case 2: {
        int w = get_int_Input("Новое общее количество цехов: ", 1, 100);
        for (int id : targets) {
            auto it = stations.find(id);
            if (it != stations.end()) {
                it->second.setWorkshopsNumbers(w);
                if (it->second.getWorkWorkshopNumbers() > w)
                    it->second.setWorkWorkshopNumbers(w);
            }
        }
        cout << "Обновлено КС: " << targets.size() << '\n';
        break;
    }
    case 3: {
        int w = get_int_Input("Новое количество работающих цехов: ", 0, 100);
        for (int id : targets) {
            auto it = stations.find(id);
            if (it != stations.end()) {
                if (w <= it->second.getWorkshopsNumbers())
                    it->second.setWorkWorkshopNumbers(w);
                else
                    it->second.setWorkWorkshopNumbers(it->second.getWorkshopsNumbers());
            }
        }
        cout << "Обновлено КС: " << targets.size() << '\n';
        break;
    }
    case 4: {
        int cls = get_int_Input("Новый класс станции (1-3): ", 1, 3);
        for (int id : targets) {
            auto it = stations.find(id);
            if (it != stations.end()) it->second.setStationClass(cls);
        }
        cout << "Обновлено КС: " << targets.size() << '\n';
        break;
    }
    }
}

static bool showAll(const string& objName) {
    cout << "\nРедактирование " << objName << "\n";
    cout << "1. Посмотреть все " << objName << "\n";
    cout << "2. Поиск по фильтру\n";
    return get_int_Input("Выберите: ", 1, 2) == 1;
}

enum class Action { Cancel, Delete, Edit, BatchEdit };

static Action chooseAction(const set<int>& found, const string& objName, set<int>& targets) {
    cout << "\n1. Редактировать все\n";
    cout << "2. Редактировать по ID\n";
    cout << "3. Удалить все\n";
    cout << "4. Удалить по ID\n";
    cout << "0. Отмена\n";
    int act = get_int_Input("Выберите действие: ", 0, 4);

    if (act == 0) return Action::Cancel;

    if (act == 1 || act == 3) {
        targets = found;
    } else {
        targets = inputIds(found, objName);
    }

    if (targets.empty()) {
        cout << "Ничего не выбрано\n";
        return Action::Cancel;
    }

    if (act == 3 || act == 4) return Action::Delete;
    if (targets.size() == 1) return Action::Edit;
    if (act == 1) return Action::BatchEdit;

    cout << "1. Пакетное редактирование выбранных объектов\n";
    cout << "2. Индивидуальное редактирование каждого объекта\n";
    cout << "0. Отмена\n";
    int mode = get_int_Input("Выберите режим: ", 0, 2);
    if (mode == 1) return Action::BatchEdit;
    if (mode == 2) return Action::Edit;
    return Action::Cancel;
}

void GTS::batchPipeOperations() {
    set<int> found;
    if (showAll("труб")) {
        for (const auto& entry : pipes) found.insert(entry.first);
        if (found.empty()) cout << "труб нет\n";
    } else {
        found = searchPipes();
        if (found.empty()) cout << "Ничего не найдено\n";
    }
    if (found.empty()) return;

    cout << "\nСписок (" << found.size() << "):\n";
    for (int id : found) printPipe(pipes.at(id));

    set<int> targets;
    Action action = chooseAction(found, "труб", targets);
    if (action == Action::Delete) {
        for (int id : targets) pipes.erase(id);
        cout << "Удалено труб: " << targets.size() << '\n';
    } else if (action == Action::BatchEdit) {
        redactPipes(targets);
    } else if (action == Action::Edit) {
        for (int id : targets) {
            auto& object = pipes.at(id);
            if (targets.size() > 1) {
                cout << "\n--- труб ID " << id << " ---\n";
                printPipe(object);
            }
            editPipe(object);
        }
    }
}

void GTS::batchCSOperations() {
    set<int> found;
    if (showAll("КС")) {
        for (const auto& entry : stations) found.insert(entry.first);
        if (found.empty()) cout << "КС нет\n";
    } else {
        found = searchCS();
        if (found.empty()) cout << "Ничего не найдено\n";
    }
    if (found.empty()) return;

    cout << "\nСписок (" << found.size() << "):\n";
    for (int id : found) printCS(stations.at(id));

    set<int> targets;
    Action action = chooseAction(found, "КС", targets);
    if (action == Action::Delete) {
        for (int id : targets) stations.erase(id);
        cout << "Удалено КС: " << targets.size() << '\n';
    } else if (action == Action::BatchEdit) {
        redactCS(targets);
    } else if (action == Action::Edit) {
        for (int id : targets) {
            auto& object = stations.at(id);
            if (targets.size() > 1) {
                cout << "\n--- КС ID " << id << " ---\n";
                printCS(object);
            }
            editCS(object);
        }
    }
}

void GTS::saveData() {
    string filename = get_string_Input("Имя файла для сохранения: ");
    ofstream out(filename);
    if (!out.is_open()) { cout << "Ошибка открытия файла\n"; return; }

    out << setprecision(numeric_limits<double>::max_digits10);
    out << "PIPES\n";
    for (const auto& [id, p] : pipes) {
        out << p.getId() << " " << p.getKilometerMark() << " "
            << p.getLength() << " " << p.getDiameter() << " "
            << p.isInRepair() << "\n";
    }
    out << "STATIONS\n";
    for (const auto& [id, c] : stations) {
        out << c.getId() << " " << c.getName() << " "
            << c.getWorkshopsNumbers() << " " << c.getWorkWorkshopNumbers() << " "
            << c.getStationClass() << "\n";
    }
    out.close();
    cout << (out ? "Сохранено\n" : "Ошибка записи файла\n");
}


static bool splitRecord(const string& line, int& id, string& name, istringstream& fields) {
    istringstream record(line);
    char separator;
    string rest;
    if (!(record >> id) || id <= 0 || id == numeric_limits<int>::max() ||
        !record.get(separator) || (separator != ' ' && separator != '\t') ||
        !getline(record, rest))
        return false;

    size_t boundary = rest.size();
    for (int i = 0; i < 3; ++i) {
        if (boundary == 0) return false;
        size_t end = rest.find_last_not_of(" \t", boundary - 1);
        if (end == string::npos) return false;
        boundary = rest.find_last_of(" \t", end);
        if (boundary == string::npos) return false;
    }

    name = rest.substr(0, boundary);
    fields.str(rest.substr(boundary + 1));
    return !name.empty();
}

void GTS::loadData() {
    string filename = get_string_Input("Имя файла для загрузки: ");
    ifstream in(filename);
    if (!in.is_open()) { cout << "Ошибка открытия файла\n"; return; }

    string line;
    if (!getline(in, line) || line != "PIPES") {
        cout << "Ошибка загрузки: ожидался заголовок PIPES\n";
        return;
    }

    decltype(pipes) loadedPipes;
    decltype(stations) loadedStations;
    bool readingStations = false;
    int maxId = 0;
    int lineNumber = 1;
    while (getline(in, line)) {
        ++lineNumber;
        if (line == "STATIONS" && !readingStations) {
            readingStations = true;
            continue;
        }

        int id;
        string name;
        istringstream fields;
        char extra;
        bool valid = false;
        if (splitRecord(line, id, name, fields)) {
            if (loadedPipes.contains(id) || loadedStations.contains(id)) {
                cout << "Ошибка загрузки: повтор ID " << id << " в строке " << lineNumber << '\n';
                return;
            }
            if (readingStations) {
                int total, active, stationClass;
                if (fields >> total >> active >> stationClass && !(fields >> extra) &&
                    total >= 1 && total <= 100 && active >= 0 && active <= total &&
                    stationClass >= 1 && stationClass <= 3) {
                    loadedStations.try_emplace(id, id, name, total, active, stationClass);
                    valid = true;
                }
            } else {
                double length;
                int diameter, repair;
                if (fields >> length >> diameter >> repair && !(fields >> extra) &&
                    isfinite(length) && length > 0 && length <= 100000 &&
                    diameter >= 1 && diameter <= 100000 && (repair == 0 || repair == 1)) {
                    loadedPipes.try_emplace(id, id, name, length, diameter, repair == 1);
                    valid = true;
                }
            }
        }
        if (!valid) {
            cout << "Ошибка загрузки: некорректная запись в строке " << lineNumber << '\n';
            return;
        }
        maxId = max(maxId, id);
    }
    if (in.bad() || !in.eof() || !readingStations) {
        cout << "Ошибка загрузки: не удалось прочитать обе секции\n";
        return;
    }

    pipes.swap(loadedPipes);
    stations.swap(loadedStations);
    reserveId(maxId);
    cout << "Загружено. Труб: " << pipes.size() << ", КС: " << stations.size() << '\n';
}
