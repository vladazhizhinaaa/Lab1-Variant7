#include "Keeper.h"
#include "Submarine.h"
#include "Sailboat.h"
#include "Motorboat.h"
#include <stdexcept>
#include <iomanip>
#include <limits>
#include <utility>

// Конструктор без параметров
Keeper::Keeper()
    : objects_(new Ship* [1]),
    size_(0), capacity_(1) {

    std::cout << "Keeper: конструктор без параметров\n";
}

// Конструктор с параметрами
Keeper::Keeper(int capacity)
    : objects_(nullptr), size_(0), capacity_(capacity) {

    if (capacity <= 0)
        throw std::invalid_argument(
            "Размер массива должен быть больше нуля");

    objects_ = new Ship * [capacity_];

    std::cout << "Keeper: конструктор с параметрами\n";
}

// Конструктор копирования
Keeper::Keeper(const Keeper& other)
    : objects_(new Ship* [other.capacity_]),
    size_(0), capacity_(other.capacity_) {

    try {
        for (int i = 0; i < other.size_; i++) {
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

// Деструктор
Keeper::~Keeper() {
    clear();
    delete[] objects_;

    std::cout << "Keeper: деструктор\n";
}

// Очистка массива
void Keeper::clear() {
    for (int i = 0; i < size_; i++) {
        delete objects_[i];
    }

    size_ = 0;
}

// Увеличение размера массива
void Keeper::resize() {
    if (capacity_ > std::numeric_limits<int>::max() / 2)
        throw std::overflow_error("Массив слишком большой");

    int newCapacity = capacity_ * 2;
    Ship** newObjects = new Ship * [newCapacity];

    for (int i = 0; i < size_; i++) {
        newObjects[i] = objects_[i];
    }

    delete[] objects_;

    objects_ = newObjects;
    capacity_ = newCapacity;
}

// Методы get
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

// Создание объекта нужного типа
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

// Добавление объекта
void Keeper::add(int type) {
    if (size_ == capacity_)
        resize();

    Ship* object = createShip(type);

    try {
        object->input();
    }
    catch (...) {
        delete object;
        throw;
    }

    objects_[size_] = object;
    size_++;

    std::cout << "\nОбъект успешно добавлен!\n";
}

// Удаление объекта
void Keeper::remove(int index) {
    getObject(index);

    delete objects_[index];

    for (int i = index; i < size_ - 1; i++) {
        objects_[i] = objects_[i + 1];
    }

    size_--;
    objects_[size_] = nullptr;

    std::cout << "\nОбъект успешно удален!\n";
}

// Изменение объекта
void Keeper::edit(int index) {
    Ship* object = getObject(index);

    std::cout << "\nВведите новые данные:\n";

    object->input();

    std::cout << "\nОбъект успешно изменен!\n";
}

// Копирование объекта
void Keeper::copy(int index) {
    Ship* object = getObject(index);

    if (size_ == capacity_)
        resize();

    objects_[size_] = object->clone();
    size_++;

    std::cout << "\nОбъект успешно скопирован!\n";
}

// Вывод всех объектов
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

// Сохранение данных в файл
void Keeper::save(const std::string& filename) const {
    std::ofstream out(filename);

    if (!out) throw std::runtime_error(
        "Не удалось открыть файл для записи");

    out << std::setprecision(
        std::numeric_limits<double>::max_digits10);

    out << size_ << '\n';

    for (int i = 0; i < size_; i++) {
        out << objects_[i]->getType() << '\n';
        objects_[i]->save(out);
    }

    out.close();

    if (!out)
        throw std::runtime_error(
            "Ошибка сохранения данных");

    std::cout << "\nДанные успешно сохранены в файл: "
        << filename << "\n";
}

// Загрузка данных из файла
void Keeper::load(const std::string& filename) {
    std::ifstream in(filename);

    if (!in)
        throw std::runtime_error(
            "Не удалось открыть файл для чтения");

    int count;

    if (!(in >> count) || count < 0)
        throw std::runtime_error(
            "Некорректное количество объектов в файле");

    Keeper temp(count > 0 ? count : 1);

    for (int i = 0; i < count; i++) {
        int type;

        if (!(in >> type))
            throw std::runtime_error(
                "Ошибка чтения типа корабля");

        Ship* object = temp.createShip(type);

        try {
            object->load(in);
        }
        catch (...) {
            delete object;
            throw;
        }

        temp.objects_[temp.size_] = object;
        temp.size_++;
    }

    std::swap(objects_, temp.objects_);
    std::swap(size_, temp.size_);
    std::swap(capacity_, temp.capacity_);

    std::cout << "\nДанные успешно загружены из файла!\n";
}

// Перегрузка оператора присваивания
Keeper& Keeper::operator=(const Keeper& other) {
    if (this != &other) {
        Keeper temp(other);

        std::swap(objects_, temp.objects_);
        std::swap(size_, temp.size_);
        std::swap(capacity_, temp.capacity_);
    }

    return *this;
}

// Перегрузка оператора индексирования
Ship& Keeper::operator[](int index) {
    return * getObject(index);
}