
#include "pipe.hpp"
#include "utils.hpp"
#include <iostream>
#include <limits>

using namespace std;

int Pipe::nextId = 1;

Pipe::Pipe(const string& km, double len, int diam, bool repair)
    : id(nextId++), kilometer_mark(km), length(len),
      diameter(diam), inRepair(repair) {}

ostream& operator<<(ostream& out, const Pipe& pipe) {
    return out << pipe.id << '\n'
               << pipe.kilometer_mark << '\n'
               << pipe.length << '\n'
               << pipe.diameter << '\n'
               << pipe.inRepair << '\n';
}

istream& operator>>(istream& in, Pipe& pipe) {
    in >> pipe.id;
    in.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(in, pipe.kilometer_mark);

    if (in >> pipe.length >> pipe.diameter >> pipe.inRepair) {
        if (pipe.id >= Pipe::nextId)
            Pipe::nextId = pipe.id + 1;
    }

    return in;
}

int Pipe::getId() const { return id; }

const string& Pipe::getKilometerMark() const {
    return kilometer_mark;
}

double Pipe::getLength() const { return length; }
int Pipe::getDiameter() const { return diameter; }
bool Pipe::isInRepair() const { return inRepair; }

void Pipe::setKilometerMark(const string& km) {
    kilometer_mark = km;
}

void Pipe::setLength(double len) {
    length = len;
}

void Pipe::setDiameter(int diam) {
    diameter = diam;
}

void Pipe::setInRepair(bool repair) {
    inRepair = repair;
}

Pipe inputPipe() {
    string km = get_string_Input("Введите название/отметку трубы: ");
    double len = readNumber<double>("Введите длину трубы: ", 0.000001, 100000);
    int diam = readNumber<int>("Введите диаметр трубы: ", 1, 100000);
    int choice = readNumber<int>("Труба в ремонте? (1 - Да, 0 - Нет): ", 0, 1);

    return Pipe(km, len, diam, choice == 1);
}

void printPipe(const Pipe& p) {
    cout << "  ID=" << p.getId()
         << " | Название: " << p.getKilometerMark()
         << " | Длина: " << p.getLength()
         << " | Диаметр: " << p.getDiameter()
         << " | Ремонт: " << (p.isInRepair() ? "Да" : "Нет")
         << '\n';
}

void editPipe(Pipe& p) {
    cout << "\nРедактирование трубы ID " << p.getId() << '\n';
    cout << "1. Изменить название/отметку\n";
    cout << "2. Изменить длину\n";
    cout << "3. Изменить диаметр\n";
    cout << "4. Изменить статус ремонта\n";

    int choice = readNumber<int>("Ваш выбор: ", 1, 4);

    switch (choice) {
    case 1:
        p.setKilometerMark(get_string_Input("Новое название: "));
        break;
    case 2:
        p.setLength(readNumber<double>("Новая длина: ", 0.000001, 100000));
        break;
    case 3:
        p.setDiameter(readNumber<int>("Новый диаметр: ", 1, 100000));
        break;
    case 4:
        p.setInRepair(readNumber<int>("В ремонте? (1 - Да, 0 - Нет): ", 0, 1) == 1);
        break;
    }
}
