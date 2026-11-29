#include "Pipe.h"

#include <iostream>
#include <sstream>

void Pipe::print() const
{
    std::cout << "--- Труба ---\n"
              << "ID: " << id << "\n"
              << "Название: " << name << "\n"
              << "Длина: " << length << " км\n"
              << "Диаметр: " << diameter << " мм\n"
              << "В ремонте: " << (underRepair ? "да" : "нет") << "\n";
}

void Pipe::save(std::ofstream &file) const
{
    file << name << "\n"
         << id << " " << length << " " << diameter << " " << underRepair << "\n";
}

bool Pipe::load(std::ifstream &file)
{
    std::string numbers;
    if (!std::getline(file, name) || name.empty() || !std::getline(file, numbers))
    {
        return false;
    }

    std::istringstream stream(numbers);
    int repair;
    if (!(stream >> id >> length >> diameter >> repair))
    {
        return false;
    }

    underRepair = (repair == 1);
    return id > 0 && length > 0 && diameter > 0 && (repair == 0 || repair == 1);
}
