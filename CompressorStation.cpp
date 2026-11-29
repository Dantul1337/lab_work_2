#include "CompressorStation.h"

#include <iostream>
#include <sstream>

void CompressorStation::print() const
{
    std::cout << "--- КС ---\n"
              << "ID: " << id << "\n"
              << "Название: " << name << "\n"
              << "Цехов всего: " << totalShops << "\n"
              << "Цехов в работе: " << activeShops << "\n"
              << "Класс станции: " << stationClass << "\n";
}

void CompressorStation::save(std::ofstream &file) const
{
    file << name << "\n"
         << id << " " << totalShops << " " << activeShops << " "
         << stationClass << "\n";
}

bool CompressorStation::load(std::ifstream &file)
{
    std::string numbers;
    if (!std::getline(file, name) || name.empty() || !std::getline(file, numbers))
    {
        return false;
    }

    std::istringstream stream(numbers);
    if (!(stream >> id >> totalShops >> activeShops >> stationClass))
    {
        return false;
    }

    return id > 0 && totalShops >= 1 && activeShops >= 0 &&
           activeShops <= totalShops && stationClass >= 1 && stationClass <= 5;
}
