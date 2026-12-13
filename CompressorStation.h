#pragma once

#include <iosfwd>
#include <string>

class CompressorStation
{
private:
    int id_ = 0;
    std::string name_;
    int totalShops_ = 0;
    int activeShops_ = 0;
    int stationClass_ = 1;

public:
    CompressorStation() = default;
    CompressorStation(int id, std::string name, int totalShops,
                      int activeShops, int stationClass);

    int getId() const;
    const std::string &getName() const;
    double getUnusedPercent() const;
    bool startShop();
    bool stopShop();

    void print() const;
    void save(std::ostream &out) const;
    bool load(std::istream &in);
};
