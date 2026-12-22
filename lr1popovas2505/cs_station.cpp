#include "cs_station.hpp"
#include "utils.hpp"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std;

int CS::nextId = 1;

int CS::generateId() {
    if (nextId == numeric_limits<int>::max())
        throw overflow_error("Закончились доступные ID объектов");
    return nextId++;
}

CS::CS(const string& name, int workshops, int working, int station)
    : id(generateId()), CS_name(name), workshops_numbers(workshops),
      work_workshop_numbers(working), stationClass(station) {}

ostream& operator<<(ostream& out, const CS& station) {
    return out << station.id << '\n' << station.CS_name << '\n'
               << station.workshops_numbers << '\n' << station.work_workshop_numbers << '\n'
               << station.stationClass << '\n';
}

istream& operator>>(istream& in, CS& station) {
    in >> station.id;
    in.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(in, station.CS_name);
    if (in >> station.workshops_numbers >> station.work_workshop_numbers >> station.stationClass) {
        if (station.id == numeric_limits<int>::max())
            in.setstate(ios::failbit);
        else if (station.id >= CS::nextId)
            CS::nextId = station.id + 1;
    }
    return in;
}

int CS::getId() const { return id; }
const string& CS::getName() const { return CS_name; }
int CS::getWorkshopsNumbers() const { return workshops_numbers; }
int CS::getWorkWorkshopNumbers() const { return work_workshop_numbers; }
int CS::getStationClass() const { return stationClass; }
double CS::getUnusedPercentage() const {
    if (workshops_numbers == 0) return 0.0;
    return 100.0 * (workshops_numbers - work_workshop_numbers) / workshops_numbers;
}

void CS::setName(const string& name) { CS_name = name; }
void CS::setWorkshopsNumbers(int workshops) { workshops_numbers = workshops; }
void CS::setWorkWorkshopNumbers(int working) { work_workshop_numbers = working; }
void CS::setStationClass(int station) { stationClass = station; }

CS inputCS() {
    string name = get_string_Input("Введите название КС: ");
    int workshops = readNumber<int>("Введите общее количество цехов (1-100): ", 1, 100);
    int working = readNumber<int>("Введите количество работающих цехов: ", 0, workshops);
    int station = readNumber<int>("Введите класс станции (1-3): ", 1, 3);
    return CS(name, workshops, working, station);
}

void printCS(const CS& c) {
    cout << "  ID=" << c.getId()
         << " | Название: " << c.getName()
         << " | Цехов: " << c.getWorkshopsNumbers()
         << " | Работает: " << c.getWorkWorkshopNumbers()
         << " | Класс: " << c.getStationClass()
         << " | Незадейств.: " << c.getUnusedPercentage() << "%\n";
}

void editCS(CS& c) {
    cout << "\nРедактирование КС ID " << c.getId() << '\n';
    cout << "1. Изменить название\n2. Изменить количество цехов\n3. Изменить количество работающих цехов\n4. Изменить класс станции\n";
    int choice = readNumber<int>("Ваш выбор: ", 1, 4);
    switch (choice) {
    case 1: c.setName(get_string_Input("Новое название: ")); break;
    case 2: {
        int w = readNumber<int>("Новое общее количество цехов: ", 1, 100);
        c.setWorkshopsNumbers(w);
        if (c.getWorkWorkshopNumbers() > w) c.setWorkWorkshopNumbers(w);
        break;
    }
    case 3: c.setWorkWorkshopNumbers(readNumber<int>("Количество работающих цехов: ", 0, c.getWorkshopsNumbers())); break;
    case 4: c.setStationClass(readNumber<int>("Класс станции (1-3): ", 1, 3)); break;
    }
}
