#pragma once
#include <iosfwd>
#include <string>

class CS {
    static int nextId;
    static int generateId();

    int id;
    std::string CS_name;
    int workshops_numbers;
    int work_workshop_numbers;
    int stationClass;
public:
    static void resetIds() { nextId = 1; }

    CS(const std::string& name, int workshops, int working, int station);
    CS() = default;
    friend std::ostream& operator<<(std::ostream& out, const CS& object);
    friend std::istream& operator>>(std::istream& in, CS& object);

    int getId() const;
    const std::string& getName() const;
    int getWorkshopsNumbers() const;
    int getWorkWorkshopNumbers() const;
    int getStationClass() const;
    double getUnusedPercentage() const;

    void setName(const std::string& name);
    void setWorkshopsNumbers(int workshops);
    void setWorkWorkshopNumbers(int working);
    void setStationClass(int station);
};

CS inputCS();
void printCS(const CS& c);
void editCS(CS& c);