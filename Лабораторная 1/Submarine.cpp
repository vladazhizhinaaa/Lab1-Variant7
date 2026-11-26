#include "Submarine.h"
#include <stdexcept>
#include <cmath>
#include <limits>

// Конструктор без параметров
Submarine::Submarine()
    : length_(0), width_(0), crew_(0),
    underwaterTime_(0), maxSpeed_(0),
    armament_("") {
    std::cout << "Подводная лодка: конструктор без параметров\n";
}

// Конструктор с параметрами
Submarine::Submarine(double length, double width,
    int crew, double underwaterTime,
    double maxSpeed, std::string armament) {

    setLength(length);
    setWidth(width);
    setCrew(crew);
    setUnderwaterTime(underwaterTime);
    setMaxSpeed(maxSpeed);
    setArmament(armament);

    std::cout << "Подводная лодка: конструктор с параметрами\n";
}

// Конструктор копирования
Submarine::Submarine(const Submarine& other)
    : Ship(other),
    length_(other.length_),
    width_(other.width_),
    crew_(other.crew_),
    underwaterTime_(other.underwaterTime_),
    maxSpeed_(other.maxSpeed_),
    armament_(other.armament_) {

    std::cout << "Подводная лодка: конструктор копирования\n";
}

// Деструктор
Submarine::~Submarine() {
    std::cout << "Подводная лодка: деструктор\n";
}

// Методы get
double Submarine::getLength() const {
    return length_;
}

double Submarine::getWidth() const {
    return width_;
}

int Submarine::getCrew() const {
    return crew_;
}

double Submarine::getUnderwaterTime() const {
    return underwaterTime_;
}

double Submarine::getMaxSpeed() const {
    return maxSpeed_;
}

std::string Submarine::getArmament() const {
    return armament_;
}

// Методы set
void Submarine::setLength(double value) {
    if (!std::isfinite(value) || value <= 0)
        throw std::invalid_argument("Длина должна быть больше нуля");
    length_ = value;
}

void Submarine::setWidth(double value) {
    if (!std::isfinite(value) || value <= 0)
        throw std::invalid_argument("Ширина должна быть больше нуля");
    width_ = value;
}

void Submarine::setCrew(int value) {
    if (value <= 0)
        throw std::invalid_argument("Численность экипажа должна быть больше нуля");
    crew_ = value;
}

void Submarine::setUnderwaterTime(double value) {
    if (!std::isfinite(value) || value < 0)
        throw std::invalid_argument("Некорректное время пребывания под водой");
    underwaterTime_ = value;
}

void Submarine::setMaxSpeed(double value) {
    if (!std::isfinite(value) || value < 0)
        throw std::invalid_argument("Скорость не может быть отрицательной");
    maxSpeed_ = value;
}

void Submarine::setArmament(std::string value) {
    armament_ = value;
}

// Перегрузка оператора присваивания
Submarine& Submarine::operator=(const Submarine& other) {
    if (this != &other) {
        length_ = other.length_;
        width_ = other.width_;
        crew_ = other.crew_;
        underwaterTime_ = other.underwaterTime_;
        maxSpeed_ = other.maxSpeed_;
        armament_ = other.armament_;
    }
    return *this;
}

// Ввод данных
void Submarine::input() {
    double length, width, time, speed;
    int crew;
    std::string armament;

    std::cout << "Введите длину (м): ";
    std::cin >> length;

    std::cout << "Введите ширину (м): ";
    std::cin >> width;

    std::cout << "Введите количество членов экипажа: ";
    std::cin >> crew;

    std::cout << "Введите время пребывания под водой (ч): ";
    std::cin >> time;

    std::cout << "Введите максимальную подводную скорость (узлы): ";
    std::cin >> speed;

    if (!std::cin)
        throw std::runtime_error("Ошибка ввода данных");

    std::cout << "Введите вооружение: ";
    std::getline(std::cin >> std::ws, armament);

    if (!std::cin)
        throw std::runtime_error("Ошибка ввода вооружения");

    Submarine temp(length, width, crew,
        time, speed, armament);

    *this = temp;
}

// Вывод данных
void Submarine::print() const {
    std::cout << "\n--- Подводная лодка ---\n";
    std::cout << "Длина: " << getLength() << " м\n";
    std::cout << "Ширина: " << getWidth() << " м\n";
    std::cout << "Экипаж: " << getCrew() << " чел.\n";
    std::cout << "Время пребывания под водой: "
        << getUnderwaterTime() << " ч\n";
    std::cout << "Максимальная подводная скорость: "
        << getMaxSpeed() << " узлов\n";
    std::cout << "Вооружение: " << getArmament() << "\n";
}

// Сохранение в файл
void Submarine::save(std::ostream& out) const {
    out << length_ << '\n'
        << width_ << '\n'
        << crew_ << '\n'
        << underwaterTime_ << '\n'
        << maxSpeed_ << '\n'
        << armament_ << '\n';
}

// Загрузка из файла
void Submarine::load(std::istream& in) {
    double length, width, time, speed;
    int crew;
    std::string armament;

    if (!(in >> length >> width >> crew >> time >> speed))
        throw std::runtime_error("Ошибка чтения файла");

    in.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n');

    if (!std::getline(in, armament))
        throw std::runtime_error("Ошибка чтения файла");

    Submarine temp(length, width, crew,
        time, speed, armament);

    *this = temp;
}

// Определение типа объекта
int Submarine::getType() const {
    return 1;
}

// Копирование объекта
Ship* Submarine::clone() const {
    return new Submarine(*this);
}