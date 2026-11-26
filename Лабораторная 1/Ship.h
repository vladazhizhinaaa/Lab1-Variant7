#ifndef SHIP_H
#define SHIP_H

#include <iostream>
#include <fstream>
#include <string>

class Ship {
public:
    Ship();
    Ship(const Ship& other);
    virtual ~Ship();

    virtual void input() = 0;
    virtual void print() const = 0;
    virtual void save(std::ostream& out) const = 0;
    virtual void load(std::istream& in) = 0;
    virtual int getType() const = 0;
    virtual Ship* clone() const = 0;
};

#endif
