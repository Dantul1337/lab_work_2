#include "Pipe.h"

#include <cmath>
#include <iostream>
#include <sstream>
#include <utility>

Pipe::Pipe(int id, std::string name, double length, int diameter, bool underRepair)
    : id_(id), name_(std::move(name)), length_(length),
      diameter_(diameter), underRepair_(underRepair)
{
}

int Pipe::getId() const { return id_; }
const std::string &Pipe::getName() const { return name_; }
bool Pipe::isUnderRepair() const { return underRepair_; }
void Pipe::setUnderRepair(bool value) { underRepair_ = value; }

void Pipe::print() const
{
    std::cout << "\n--- Труба ---\n"
              << "ID: " << id_ << '\n'
              << "Название: " << name_ << '\n'
              << "Длина: " << length_ << " км\n"
              << "Диаметр: " << diameter_ << " мм\n"
              << "В ремонте: " << (underRepair_ ? "да" : "нет") << '\n';
}

void Pipe::save(std::ostream &out) const
{
    out << name_ << '\n'
        << id_ << ' ' << length_ << ' '
        << diameter_ << ' ' << underRepair_ << '\n';
}

bool Pipe::load(std::istream &in)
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
    double length = 0.0;
    int diameter = 0;
    int repair = 0;
    std::string extra;

    if (!(row >> id >> length >> diameter >> repair) || (row >> extra))
        return false;
    if (id <= 0 || !std::isfinite(length) || length < 0.001 || length > 10000 ||
        diameter < 1 || diameter > 3000 || (repair != 0 && repair != 1))
        return false;

    id_ = id;
    name_ = std::move(name);
    length_ = length;
    diameter_ = diameter;
    underRepair_ = (repair == 1);
    return true;
}
