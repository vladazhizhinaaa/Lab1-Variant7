#ifndef KEEPER_H
#define KEEPER_H

#include "Ship.h"

class Keeper {
private:
    Ship** objects_;
    int size_;
    int capacity_;

    void resize();
    void clear();
    Ship* createShip(int type) const;

public:
    Keeper();
    Keeper(int capacity);
    Keeper(const Keeper& other);
    ~Keeper();

    int getSize() const;
    int getCapacity() const;
    Ship* getObject(int index) const;

    void add(int type);
    void remove(int index);
    void edit(int index);
    void copy(int index);
    void print() const;

    void save(const std::string& filename) const;
    void load(const std::string& filename);

    Keeper& operator=(const Keeper& other);
    Ship& operator[](int index);
};

#endif
