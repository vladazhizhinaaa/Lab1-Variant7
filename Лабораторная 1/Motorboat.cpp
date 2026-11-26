#include "Motorboat.h"
#include <stdexcept>
#include <cmath>
#include <limits>

// Конструктор без параметров
Motorboat::Motorboat()
    : purpose_(""), material_(""),
    performance_(""), speed_(0), capacity_(0) {

    std::cout << "Катер: конструктор без параметров\n";
}

// Конструктор с параметрами
Motorboat::Motorboat(std::string purpose,
    std::string material,
    std::string performance,
    double speed, int capacity) {

    setPurpose(purpose);
    setMaterial(material);
    setPerformance(performance);
    setSpeed(speed);
    setCapacity(capacity);

    std::cout << "Катер: конструктор с параметрами\n";
}

// Конструктор копирования
Motorboat::Motorboat(const Motorboat& other)
    : Ship(other),
    purpose_(other.purpose_),
    material_(other.material_),
    performance_(other.performance_),
    speed_(other.speed_),
    capacity_(other.capacity_) {

    std::cout << "Катер: конструктор копирования\n";
}

// Деструктор
Motorboat::~Motorboat() {
    std::cout << "Катер: деструктор\n";
}

// Методы get
std::string Motorboat::getPurpose() const {
    return purpose_;
}

std::string Motorboat::getMaterial() const {
    return material_;
}

std::string Motorboat::getPerformance() const {
    return performance_;
}

double Motorboat::getSpeed() const {
    return speed_;
}

int Motorboat::getCapacity() const {
    return capacity_;
}

// Методы set
void Motorboat::setPurpose(std::string value) {
    if (value.empty())
        throw std::invalid_argument("Не указано назначение катера");

    purpose_ = value;
}

void Motorboat::setMaterial(std::string value) {
    if (value.empty())
        throw std::invalid_argument("Не указан материал корпуса");

    material_ = value;
}

void Motorboat::setPerformance(std::string value) {
    if (value.empty())
        throw std::invalid_argument("Не указаны ходовые качества");

    performance_ = value;
}

void Motorboat::setSpeed(double value) {
    if (!std::isfinite(value) || value < 0)
        throw std::invalid_argument("Скорость не может быть отрицательной");

    speed_ = value;
}

void Motorboat::setCapacity(int value) {
    if (value <= 0)
        throw std::invalid_argument("Количество людей должно быть больше нуля");

    capacity_ = value;
}

// Перегрузка оператора присваивания
Motorboat& Motorboat::operator=(const Motorboat& other) {
    if (this != &other) {
        purpose_ = other.purpose_;
        material_ = other.material_;
        performance_ = other.performance_;
        speed_ = other.speed_;
        capacity_ = other.capacity_;
    }

    return *this;
}

// Ввод данных
void Motorboat::input() {
    std::string purpose, material, performance;
    double speed;
    int capacity;

    std::cout << "Введите назначение катера: ";
    std::getline(std::cin >> std::ws, purpose);

    std::cout << "Введите материал корпуса: ";
    std::getline(std::cin, material);

    std::cout << "Введите ходовые качества: ";
    std::getline(std::cin, performance);

    std::cout << "Введите скорость (узлы): ";
    std::cin >> speed;

    std::cout << "Введите максимальное количество людей на борту: ";
    std::cin >> capacity;

    if (!std::cin)
        throw std::runtime_error("Ошибка ввода данных");

    Motorboat temp(purpose, material,
        performance, speed, capacity);

    *this = temp;
}

// Вывод данных
void Motorboat::print() const {
    std::cout << "\n--- Катер ---\n";
    std::cout << "Назначение: " << getPurpose() << "\n";
    std::cout << "Материал корпуса: " << getMaterial() << "\n";
    std::cout << "Ходовые качества: " << getPerformance() << "\n";
    std::cout << "Скорость: " << getSpeed() << " узлов\n";
    std::cout << "Максимальное количество людей на борту: "
        << getCapacity() << "\n";
}

// Сохранение в файл
void Motorboat::save(std::ostream& out) const {
    out << purpose_ << '\n'
        << material_ << '\n'
        << performance_ << '\n'
        << speed_ << '\n'
        << capacity_ << '\n';
}

// Загрузка из файла
void Motorboat::load(std::istream& in) {
    std::string purpose, material, performance;
    double speed;
    int capacity;

    if (!std::getline(in >> std::ws, purpose) ||
        !std::getline(in, material) ||
        !std::getline(in, performance))
        throw std::runtime_error("Ошибка чтения файла");

    if (!(in >> speed >> capacity))
        throw std::runtime_error("Ошибка чтения файла");

    in.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n');

    Motorboat temp(purpose, material,
        performance, speed, capacity);

    *this = temp;
}

// Определение типа объекта
int Motorboat::getType() const {
    return 3;
}

// Копирование объекта
Ship* Motorboat::clone() const {
    return new Motorboat(*this);
} 