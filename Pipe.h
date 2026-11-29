#ifndef PIPE_H
#define PIPE_H

#include <cstdint>
#include <fstream>
#include <string>

class Pipe
{
public:
    uint64_t id = 0;
    std::string name;
    double length = 0.0;
    int diameter = 0;
    bool underRepair = false;

    void print() const;
    void save(std::ofstream &file) const;
    bool load(std::ifstream &file);
};

#endif
