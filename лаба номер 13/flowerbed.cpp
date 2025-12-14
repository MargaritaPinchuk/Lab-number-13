#include "flowerbed.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <stdexcept>

using std::cout;
using std::cerr;
using std::string;
using std::vector;
using std::list;
using std::set;
using std::ifstream;
using std::ofstream;
using std::istringstream;
using std::ostringstream;
using std::getline;
using std::stoi;
using std::sort;
using std::transform;
using std::find;
using std::runtime_error;

// Приведение строки к нижнему регистру
string Flowerbed::toLower(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return result;
}

// Конструкторы
Flowerbed::Flowerbed() : number(0), shape("") {}

Flowerbed::Flowerbed(int num, const string& shp, const list<string>& flw)
    : number(num), shape(shp), flowers(flw) {
    // Приводим все данные к нижнему регистру
    shape = toLower(shape);
    for (auto& flower : flowers) {
        flower = toLower(flower);
    }
}

// Геттеры
int Flowerbed::getNumber() const { return number; }
string Flowerbed::getShape() const { return shape; }
list<string> Flowerbed::getFlowers() const { return flowers; }

// Проверка наличия цветка на клумбе
bool Flowerbed::hasFlower(const string& flower) const {
    string flowerLower = toLower(flower);
    return find(flowers.begin(), flowers.end(), flowerLower) != flowers.end();
}

// Добавление цветка
void Flowerbed::addFlower(const string& flower) {
    string flowerLower = toLower(flower);
    if (!hasFlower(flowerLower)) {
        flowers.push_back(flowerLower);
    }
}

// Удаление цветка
void Flowerbed::removeFlower(const string& flower) {
    string flowerLower = toLower(flower);
    flowers.remove(flowerLower);
}

// Замена цветка
void Flowerbed::replaceFlower(const string& oldFlower, const string& newFlower) {
    string oldLower = toLower(oldFlower);
    string newLower = toLower(newFlower);

    auto it = find(flowers.begin(), flowers.end(), oldLower);
    if (it != flowers.end()) {
        *it = newLower;
    }
}

// Вывод информации о клумбе
void Flowerbed::printInfo() const {
    cout << "Клумба номер:" << number << '\n';
    cout << "Форма: " << shape << '\n';
    cout << "Цветы: ";

    bool first = true;
    for (const auto& flower : flowers) {
        if (!first) cout << ", ";
        cout << flower;
        first = false;
    }
    cout << '\n';
}

// Чтение данных из файла
vector<Flowerbed> Flowerbed::readFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Ошибка: не удалось открыть файл! " + filename);
    }

    vector<Flowerbed> flowerbeds;
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        istringstream iss(line);
        string numberStr, shape, flowersStr;

        if (getline(iss, numberStr, ';') && getline(iss, shape, ';') && getline(iss, flowersStr)) {

            int number = stoi(numberStr);
            list<string> flowersList;

            istringstream flowersStream(flowersStr);
            string flower;

            while (getline(flowersStream, flower, ',')) {
                flowersList.push_back(flower);
            }

            flowerbeds.push_back(Flowerbed(number, shape, flowersList));
        }
    }

    file.close();

    if (flowerbeds.empty()) {
        throw runtime_error("Файл пуст или содержит некорректные данные!");
    }

    cout << "Загружено " << flowerbeds.size() << " клумб\n";
    return flowerbeds;
}

// Сортировка клумб
void Flowerbed::sortFlowerbeds(vector<Flowerbed>& flowerbeds) {
    sort(flowerbeds.begin(), flowerbeds.end());
}

// Оператор сравнения для сортировки
bool Flowerbed::operator<(const Flowerbed& other) const {
    // Основной ключ: форма клумбы (убывание)
    if (shape != other.shape) {
        return shape > other.shape;
    }
    // Вторичный ключ: номер клумбы (возрастание)
    return number < other.number;
}

// Получение всех уникальных цветов
set<string> getAllUniqueFlowers(const vector<Flowerbed>& flowerbeds) {
    set<string> uniqueFlowers;

    for (const auto& flowerbed : flowerbeds) {
        list<string> flowers = flowerbed.getFlowers();
        for (const auto& flower : flowers) {
            uniqueFlowers.insert(flower);
        }
    }

    return uniqueFlowers;
}

// Поиск клумб без заданного цветка
vector<int> findFlowerbedsWithoutFlower(const vector<Flowerbed>& flowerbeds,
    const string& flower) {
    vector<int> result;

    for (const auto& flowerbed : flowerbeds) {
        if (!flowerbed.hasFlower(flower)) {
            result.push_back(flowerbed.getNumber());
        }
    }

    return result;
}

// Поиск цветка, растущего на всех клумбах
string findFlowerOnAllFlowerbeds(const vector<Flowerbed>& flowerbeds) {
    if (flowerbeds.empty()) return "";

    // Берем цветы с первой клумбы как кандидаты
    list<string> firstFlowers = flowerbeds[0].getFlowers();

    for (const auto& candidate : firstFlowers) {
        bool onAllFlowerbeds = true;

        for (size_t i = 1; i < flowerbeds.size(); ++i) {
            if (!flowerbeds[i].hasFlower(candidate)) {
                onAllFlowerbeds = false;
                break;
            }
        }

        if (onAllFlowerbeds) {
            return candidate;
        }
    }

    return "";
}

// Подсчет клумб с заданным количеством цветов
int countFlowerbedsWithExactFlowers(const vector<Flowerbed>& flowerbeds,
    int flowerCount) {
    int count{ 0 };

    for (const auto& flowerbed : flowerbeds) {
        if (flowerbed.getFlowers().size() == flowerCount) {
            count++;
        }
    }

    return count;
}

// Замена цветка во всех клумбах
void replaceFlowerInAll(vector<Flowerbed>& flowerbeds,
    const string& oldFlower,
    const string& newFlower) {
    for (auto& flowerbed : flowerbeds) {
        flowerbed.replaceFlower(oldFlower, newFlower);
    }
}