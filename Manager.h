#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>

#include "CompressorStation.h"
#include "Pipe.h"

class Manager
{
private:
    std::unordered_map<int, Pipe> pipes_;
    std::unordered_map<int, CompressorStation> stations_;
    int nextObjectId_ = 1;

    void printMenu() const;
    void addPipe();
    void addStation();
    void showAll() const;
    void managePipes();
    void manageStations();

    std::unordered_set<int> findPipes() const;
    std::unordered_set<int> findStations() const;
    std::unordered_set<int> selectObjects(const std::unordered_set<int> &found,
                                          const std::string &objectName) const;
    void processPipes(const std::unordered_set<int> &found);
    void processStations(const std::unordered_set<int> &found);
    std::string idsToString(const std::unordered_set<int> &ids) const;

    void save() const;
    void load();

public:
    void run();
};