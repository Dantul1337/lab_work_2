#pragma once

#include <iosfwd>
#include <string>

class Pipe
{
private:
    int id_ = 0;
    std::string name_;
    double length_ = 0.0;
    int diameter_ = 0;
    bool underRepair_ = false;

public:
    Pipe() = default;
    Pipe(int id, std::string name, double length, int diameter, bool underRepair);

    int getId() const;
    const std::string &getName() const;
    bool isUnderRepair() const;
    void setUnderRepair(bool value);

    void print() const;
    void save(std::ostream &out) const;
    bool load(std::istream &in);
};
