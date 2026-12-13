#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <set>
#include <iostream>
#include "pipe.hpp"
#include "cs_station.hpp"
#include "utils.hpp"

class GTS {
public:
    void addPipe(const Pipe& pipe);
    void addCS(const CS& station);
    void printAll() const;
    void saveData();
    void loadData();

    void batchPipeOperations();
    void batchCSOperations();

private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, CS> stations;

    std::set<int> searchPipes();
    std::set<int> searchCS();
    void redactPipes(const std::set<int>& targets);
    void redactCS(const std::set<int>& targets);
};
