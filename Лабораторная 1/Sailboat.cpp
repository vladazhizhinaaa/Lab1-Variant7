#include "Sailboat.h"
#include <stdexcept>
#include <cmath>
#include <limits>

// Конструктор без параметров
Sailboat::Sailboat()
    : sailType_(""), name_(""), purpose_(""),
    length_(0), speed_(0), crew_(0) {

    std::cout << "Парусник: конструктор без параметров\n";
}

// Конструктор с параметрами
Sailboat::Sailboat(std::string sailType,
    std::string name, std::string purpose,
    double length, double speed, int crew) {

    setSailType(sailType);
    setName(name);
    setPurpose(purpose);
    setLength(length);
    setSpeed(speed);
    setCrew(crew);

    std::cout << "Парусник: конструктор с параметрами\n";
}

// Конструктор копирования
Sailboat::Sailboat(const Sailboat& other)
    : Ship(other),
    sailType_(other.sailType_),
    name_(other.name_),
    purpose_(other.purpose_),
    length_(other.length_),
    speed_(other.speed_),
    crew_(other.crew_) {

    std::cout << "Парусник: конструктор копирования\n";
}

// Деструктор
Sailboat::~Sailboat() {
    std::cout << "Парусник: деструктор\n";
}

// Методы get
std::string Sailboat::getSailType() const {
    return sailType_;
}

std::string Sailboat::getName() const {
    return name_;
}

std::string Sailboat::getPurpose() const {
    return purpose_;
}

double Sailboat::getLength() const {
    return length_;
}

double Sailboat::getSpeed() const {
    return speed_;
}

int Sailboat::getCrew() const {
    return crew_;
}

// Методы set
void Sailboat::setSailType(std::string value) {
    if (value.empty())
        throw std::invalid_argument("Не указан тип парусника");

    sailType_ = value;
}

void Sailboat::setName(std::string value) {
    if (value.empty())
        throw std::invalid_argument("Не указано название");

    name_ = value;
}

void Sailboat::setPurpose(std::string value) {
    if (value != "Мирный" && value != "Военный")
        throw std::invalid_argument("Некорректное назначение");

    purpose_ = value;
}

void Sailboat::setLength(double value) {
    if (!std::isfinite(value) || value <= 0)
        throw std::invalid_argument("Длина должна быть больше нуля");

    length_ = value;
}

void Sailboat::setSpeed(double value) {
    if (!std::isfinite(value) || value < 0)
        throw std::invalid_argument("Скорость не может быть отрицательной");

    speed_ = value;
}

void Sailboat::setCrew(int value) {
    if (value <= 0)
        throw std::invalid_argument("Численность экипажа должна быть больше нуля");

    crew_ = value;
}

// Перегрузка оператора присваивания
Sailboat& Sailboat::operator=(const Sailboat& other) {
    if (this != &other) {
        sailType_ = other.sailType_;
        name_ = other.name_;
        purpose_ = other.purpose_;
        length_ = other.length_;
        speed_ = other.speed_;
        crew_ = other.crew_;
    }

    return *this;
}

// Ввод данных
void Sailboat::input() {
    std::string sailType, name, purpose;
    double length, speed;
    int crew, choice;

    std::cout << "Введите тип парусника: ";
    std::getline(std::cin >> std::ws, sailType);

    std::cout << "Введите название парусника: ";
    std::getline(std::cin, name);

    std::cout << "Выберите назначение парусника:\n";
    std::cout << "1. Мирный\n";
    std::cout << "2. Военный\n";
    std::cout << "Ваш выбор: ";

    if (!(std::cin >> choice))
        throw std::runtime_error("Ошибка ввода данных");

    if (choice == 1)
        purpose = "Мирный";
    else if (choice == 2)
        purpose = "Военный";
    else
        throw std::invalid_argument("Некорректный выбор");

    std::cout << "Введите длину корпуса (м): ";
    std::cin >> length;

    std::cout << "Введите скорость перемещения (узлы): ";
    std::cin >> speed;

    std::cout << "Введите количество членов экипажа: ";
    std::cin >> crew;

    if (!std::cin)
        throw std::runtime_error("Ошибка ввода данных");

    Sailboat temp(sailType, name, purpose,
        length, speed, crew);

    *this = temp;
}

// Вывод данных
void Sailboat::print() const {
    std::cout << "\n--- Парусник ---\n";
    std::cout << "Тип парусника: " << getSailType() << "\n";
    std::cout << "Название: " << getName() << "\n";
    std::cout << "Назначение: " << getPurpose() << "\n";
    std::cout << "Длина корпуса: " << getLength() << " м\n";
    std::cout << "Скорость перемещения: " << getSpeed() << " узлов\n";
    std::cout << "Экипаж: " << getCrew() << " чел.\n";
}

// Сохранение в файл
void Sailboat::save(std::ostream& out) const {
    out << sailType_ << '\n'
        << name_ << '\n'
        << purpose_ << '\n'
        << length_ << '\n'
        << speed_ << '\n'
        << crew_ << '\n';
}

// Загрузка из файла
void Sailboat::load(std::istream& in) {
    std::string sailType, name, purpose;
    double length, speed;
    int crew;

    if (!std::getline(in >> std::ws, sailType) ||
        !std::getline(in, name) ||
        !std::getline(in, purpose))
        throw std::runtime_error("Ошибка чтения файла");

    if (!(in >> length >> speed >> crew))
        throw std::runtime_error("Ошибка чтения файла");

    in.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n');

    Sailboat temp(sailType, name, purpose,
        length, speed, crew);

    *this = temp;
}

// Определение типа объекта
int Sailboat::getType() const {
    return 2;
}

// Копирование объекта
Ship* Sailboat::clone() const {
    return new Sailboat(*this);
}