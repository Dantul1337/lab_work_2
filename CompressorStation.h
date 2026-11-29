#ifndef COMPRESSOR_STATION_H
#define COMPRESSOR_STATION_H

#include <cstdint>
#include <fstream>
#include <string>

class CompressorStation
{
public:
    uint64_t id = 0;
    std::string name;
    int totalShops = 0;
    int activeShops = 0;
    int stationClass = 1;

    void print() const;
    void save(std::ofstream &file) const;
    bool load(std::ifstream &file);
};

#endif
