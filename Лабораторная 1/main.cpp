#include "Keeper.h"
#include <iostream>
#include <stdexcept>
#include <limits>
#include <string>
#include <sstream>

#define NOMINMAX
#include <windows.h>

// Вывод главного меню
void showMenu() {
    std::cout << "\n========== КОРАБЛЬ ==========\n";
    std::cout << "1. Добавить подводную лодку\n";
    std::cout << "2. Добавить парусник\n";
    std::cout << "3. Добавить катер\n";
    std::cout << "4. Вывести все объекты\n";
    std::cout << "5. Изменить объект\n";
    std::cout << "6. Удалить объект\n";
    std::cout << "7. Сохранить данные в файл\n";
    std::cout << "8. Загрузить данные из файла\n";
    std::cout << "9. Копировать объект\n";
    std::cout << "10. Вывести отдельный объект\n";
    std::cout << "0. Выход\n";
    std::cout << "=============================\n";
    std::cout << "Выберите действие: ";
}

// Улучшенная проверка ввода целого числа
int readNumber() {
    std::string line;
    int number;
    char extra;

    if (!std::getline(std::cin >> std::ws, line))
        throw std::runtime_error("Ошибка ввода");

    std::istringstream stream(line);

    if (!(stream >> number) || (stream >> extra))
        throw std::invalid_argument(
            "Введите только целое число");

    return number;
}

// Выбор объекта по номеру
int selectObject(const Keeper& keeper) {
    if (keeper.getSize() == 0)
        throw std::runtime_error(
            "Список кораблей пуст");

    keeper.print();

    std::cout << "\nВведите номер объекта: ";

    int number = readNumber();

    if (number <= 0 || number > keeper.getSize())
        throw std::out_of_range(
            "Объект с таким номером не существует");

    return number - 1;
}

// Ввод названия файла
std::string readFilename() {
    std::string filename;

    std::cout << "Введите имя файла (например, ships.txt): ";

    if (!std::getline(std::cin >> std::ws, filename))
        throw std::runtime_error("Ошибка ввода");

    if (filename.empty())
        throw std::invalid_argument(
            "Некорректное имя файла");

    return filename;
}

// Главная функция
int main() {
    // Настройка русского языка
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Keeper keeper;

    while (true) {
        try {
            showMenu();

            int choice = readNumber();

            switch (choice) {
            case 1:
                keeper.add(1);
                break;

            case 2:
                keeper.add(2);
                break;

            case 3:
                keeper.add(3);
                break;

            case 4:
                keeper.print();
                break;

            case 5:
                keeper.edit(selectObject(keeper));
                break;

            case 6:
                keeper.remove(selectObject(keeper));
                break;

            case 7:
                keeper.save(readFilename());
                break;

            case 8:
                keeper.load(readFilename());
                break;

            case 9:
                keeper.copy(selectObject(keeper));
                break;

            case 10:
                keeper[selectObject(keeper)].print();
                break;

            case 0:
                std::cout << "\nЗавершение работы программы.\n";
                return 0;

            default:
                throw std::invalid_argument(
                    "Такого пункта меню не существует");
            }
        }
        catch (const std::exception& error) {
            std::cout << "\nОшибка: "
                << error.what() << "\n";

            if (std::cin.eof())
                return 0;

            // Очистка потока при ошибке ввода
            if (std::cin.fail()) {
                std::cin.clear();

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n');
            }

            std::cout << "Попробуйте еще раз.\n";
        }
    }
}