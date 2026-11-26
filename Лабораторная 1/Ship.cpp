#include "Ship.h"

Ship::Ship() {
    std::cout << "Корабль: конструктор без параметров\n";
}

Ship::Ship(const Ship& other) {
    std::cout << "Корабль: конструктор копирования\n";
}

Ship::~Ship() {
    std::cout << "Корабль: деструктор\n";
}