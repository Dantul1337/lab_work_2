#include "CompressorStation.h"

#include <iostream>
#include <sstream>
#include <utility>

CompressorStation::CompressorStation(int id, std::string name, int totalShops,
                                     int activeShops, int stationClass)
    : id_(id), name_(std::move(name)), totalShops_(totalShops),
      activeShops_(activeShops), stationClass_(stationClass)
{
}

int CompressorStation::getId() const { return id_; }
const std::string &CompressorStation::getName() const { return name_; }

double CompressorStation::getUnusedPercent() const
{
    return 100.0 * (totalShops_ - activeShops_) / totalShops_;
}

bool CompressorStation::startShop()
{
    if (activeShops_ == totalShops_)
        return false;
    ++activeShops_;
    return true;
}

bool CompressorStation::stopShop()
{
    if (activeShops_ == 0)
        return false;
    --activeShops_;
    return true;
}

void CompressorStation::print() const
{
    std::cout << "\n--- Компрессорная станция ---\n"
              << "ID: " << id_ << '\n'
              << "Название: " << name_ << '\n'
              << "Всего цехов: " << totalShops_ << '\n'
              << "Работающих цехов: " << activeShops_ << '\n'
              << "Незадействовано: " << getUnusedPercent() << "%\n"
              << "Класс станции: " << stationClass_ << '\n';
}

void CompressorStation::save(std::ostream &out) const
{
    out << name_ << '\n'
        << id_ << ' ' << totalShops_ << ' '
        << activeShops_ << ' ' << stationClass_ << '\n';
}

bool CompressorStation::load(std::istream &in)
{
    std::string name;
    std::string data;
    if (!std::getline(in, name) || !std::getline(in, data))
        return false;

    if (!name.empty() && name.back() == '\r')
        name.pop_back();
    if (name.find_first_not_of(" \t\r\n") == std::string::npos)
        return false;

    std::istringstream row(data);
    int id = 0;
    int totalShops = 0;
    int activeShops = 0;
    int stationClass = 0;
    std::string extra;

    if (!(row >> id >> totalShops >> activeShops >> stationClass) || (row >> extra))
        return false;
    if (id <= 0 || totalShops < 1 || totalShops > 1000 ||
        activeShops < 0 || activeShops > totalShops ||
        stationClass < 1 || stationClass > 5)
        return false;

    id_ = id;
    name_ = std::move(name);
    totalShops_ = totalShops;
    activeShops_ = activeShops;
    stationClass_ = stationClass;
    return true;
}
