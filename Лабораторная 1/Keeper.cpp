#include "Keeper.h"
#include "Submarine.h"
#include "Sailboat.h"
#include "Motorboat.h"
#include <stdexcept>
#include <iomanip>
#include <limits>
#include <utility>
#include <fstream>
#include <memory>

Keeper::Keeper()
    : objects_(new Ship* [1]),
    size_(0), capacity_(1) {
    std::cout << "Keeper: конструктор без параметров\n";
}

Keeper::Keeper(int capacity)
    : objects_(nullptr),
    size_(0), capacity_(capacity) {

    if (capacity <= 0)
        throw std::invalid_argument(
            "Размер массива должен быть больше нуля");

    objects_ = new Ship * [capacity_];

    std::cout << "Keeper: конструктор с параметрами\n";
}

Keeper::Keeper(const Keeper& other)
    : objects_(new Ship* [other.capacity_]),
    size_(0), capacity_(other.capacity_) {

    try {
        for (int i = 0; i < other.size_ && i < capacity_; i++) {
            objects_[size_] = other.objects_[i]->clone();
            size_++;
        }
    }
    catch (...) {
        clear();
        delete[] objects_;
        throw;
    }

    std::cout << "Keeper: конструктор копирования\n";
}

Keeper::~Keeper() {
    clear();
    delete[] objects_;

    std::cout << "Keeper: деструктор\n";
}

void Keeper::clear() {
    for (int i = 0; i < size_; i++)
        delete objects_[i];

    size_ = 0;
}

void Keeper::resize() {
    if (capacity_ > std::numeric_limits<int>::max() / 2)
        throw std::overflow_error(
            "Массив слишком большой");

    int newCapacity = capacity_ * 2;
    Ship** newObjects = new Ship * [newCapacity];

    for (int i = 0; i < size_; i++)
        newObjects[i] = objects_[i];

    delete[] objects_;

    objects_ = newObjects;
    capacity_ = newCapacity;
}

int Keeper::getSize() const {
    return size_;
}

int Keeper::getCapacity() const {
    return capacity_;
}

Ship* Keeper::getObject(int index) const {
    if (index < 0 || index >= size_)
        throw std::out_of_range(
            "Объект с таким номером не существует");

    return objects_[index];
}

Ship* Keeper::createShip(int type) const {
    switch (type) {
    case 1:
        return new Submarine();
    case 2:
        return new Sailboat();
    case 3:
        return new Motorboat();
    default:
        throw std::invalid_argument(
            "Неизвестный тип корабля");
    }
}

void Keeper::add(int type) {
    if (size_ == capacity_)
        resize();

    std::unique_ptr<Ship> object(createShip(type));

    object->input();

    objects_[size_] = object.release();
    size_++;

    std::cout << "\nОбъект успешно добавлен!\n";
}

void Keeper::remove(int index) {
    getObject(index);

    delete objects_[index];

    for (int i = index; i < size_ - 1; i++)
        objects_[i] = objects_[i + 1];

    size_--;
    objects_[size_] = nullptr;

    std::cout << "\nОбъект успешно удален!\n";
}

void Keeper::edit(int index) {
    Ship* object = getObject(index);

    std::unique_ptr<Ship> updated(object->clone());

    std::cout << "\nВведите новые данные:\n";

    updated->input();

    delete objects_[index];
    objects_[index] = updated.release();

    std::cout << "\nОбъект успешно изменен!\n";
}

void Keeper::copy(int index) {
    Ship* object = getObject(index);

    if (size_ == capacity_)
        resize();

    objects_[size_] = object->clone();
    size_++;

    std::cout << "\nОбъект успешно скопирован!\n";
}

void Keeper::print() const {
    if (size_ == 0) {
        std::cout << "\nСписок кораблей пуст.\n";
        return;
    }

    std::cout << "\n===== СПИСОК КОРАБЛЕЙ =====\n";

    for (int i = 0; i < size_; i++) {
        std::cout << "\nОбъект № " << i + 1 << "\n";

        objects_[i]->print();

        std::cout << "--------------------------\n";
    }

    std::cout << "\nВсего объектов: " << size_ << "\n";
}

// Улучшенное сохранение данных
void Keeper::save(const std::string& filename) const {
    if (filename.empty())
        throw std::invalid_argument(
            "Имя файла не должно быть пустым");

    std::ofstream out(filename);

    if (!out.is_open())
        throw std::runtime_error(
            "Не удалось открыть файл для записи");
    out << std::setprecision(
        std::numeric_limits<double>::max_digits10);

    out << size_ << '\n';

    for (int i = 0; i < size_; i++) {
        out << objects_[i]->getType() << '\n';

        objects_[i]->save(out);

        if (!out)
            throw std::runtime_error(
                "Ошибка записи данных корабля № " +
                std::to_string(i + 1));
    }

    out.flush();

    if (!out)
        throw std::runtime_error(
            "Ошибка записи данных в файл");

    out.close();

    if (!out)
        throw std::runtime_error(
            "Ошибка закрытия файла");

    std::cout << "\nДанные успешно сохранены!\n";
    std::cout << "Файл: " << filename << "\n";
    std::cout << "Сохранено объектов: "
        << size_ << "\n";
}

// Улучшенная загрузка данных
void Keeper::load(const std::string& filename) {
    if (filename.empty())
        throw std::invalid_argument(
            "Имя файла не должно быть пустым");

    std::ifstream in(filename);

    if (!in.is_open())
        throw std::runtime_error(
            "Не удалось открыть файл для чтения");

    int count;

    if (!(in >> count) || count < 0)
        throw std::runtime_error(
            "Некорректное количество объектов");

    Keeper temp;

    for (int i = 0; i < count; i++) {
        int type;

        if (!(in >> type))
            throw std::runtime_error(
                "Ошибка чтения типа корабля № " +
                std::to_string(i + 1));

        if (type < 1 || type > 3)
            throw std::runtime_error(
                "Недопустимый тип корабля");

        std::unique_ptr<Ship> object(
            temp.createShip(type));

        object->load(in);

        if (!in)
            throw std::runtime_error(
                "Повреждены данные корабля № " +
                std::to_string(i + 1));

        if (temp.size_ == temp.capacity_)
            temp.resize();

        temp.objects_[temp.size_] = object.release();
        temp.size_++;
    }

    in >> std::ws;

    if (in.bad())
        throw std::runtime_error(
            "Ошибка чтения файла");

    if (!in.eof())
        throw std::runtime_error(
            "В файле обнаружены лишние данные");

    // Заменяем данные только после успешной проверки
    std::swap(objects_, temp.objects_);
    std::swap(size_, temp.size_);
    std::swap(capacity_, temp.capacity_);

    std::cout << "\nДанные успешно загружены!\n";
    std::cout << "Загружено объектов: "
        << size_ << "\n";
}

Keeper& Keeper::operator=(const Keeper& other) {
    if (this != &other) {
        Keeper temp(other);

        std::swap(objects_, temp.objects_);
        std::swap(size_, temp.size_);
        std::swap(capacity_, temp.capacity_);
    }

    return *this;
}

Ship& Keeper::operator[](int index) {
    return *getObject(index);
}