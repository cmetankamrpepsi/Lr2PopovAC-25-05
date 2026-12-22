#pragma once
#include <iosfwd>
#include <string>

class Pipe {
    static int nextId;
    static int generateId();

    int id;
    std::string kilometer_mark;
    double length;
    int diameter;
    bool inRepair;
public:
    static void resetIds() { nextId = 1; }

    Pipe(const std::string& km, double len, int diam, bool repair);
    Pipe() = default;
    friend std::ostream& operator<<(std::ostream& out, const Pipe& object);
    friend std::istream& operator>>(std::istream& in, Pipe& object);

    int getId() const;
    const std::string& getKilometerMark() const;
    double getLength() const;
    int getDiameter() const;
    bool isInRepair() const;

    bool setKilometerMark(const std::string& km);
    bool setLength(double len);
    bool setDiameter(int diam);
    void setInRepair(bool repair);
};

Pipe inputPipe();
void printPipe(const Pipe& p);
void editPipe(Pipe& p);