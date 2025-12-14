#ifndef FLOWERBED_H
#define FLOWERBED_H

#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>

class Flowerbed {
private:
    int number;                      // номер клумбы
    std::string shape;               // геометрическая форма клумбы
    std::list<std::string> flowers;  // перечень цветов

    // Приведение строки к нижнему регистру 
    static std::string toLower(const std::string& str);

public:
    // Конструкторы
    Flowerbed();
    Flowerbed(int num, const std::string& shp, const std::list<std::string>& flw);

    // Геттеры
    int getNumber() const;
    std::string getShape() const;
    std::list<std::string> getFlowers() const;

    // Методы для работы с цветами
    bool hasFlower(const std::string& flower) const;
    void addFlower(const std::string& flower);
    void removeFlower(const std::string& flower);
    void replaceFlower(const std::string& oldFlower, const std::string& newFlower);

    // Метод для вывода информации
    void printInfo() const;

    // Статические методы для обработки коллекций
    static std::vector<Flowerbed> readFromFile(const std::string& filename);
    static void sortFlowerbeds(std::vector<Flowerbed>& flowerbeds);

    // Операторы сравнения для сортировки
    bool operator<(const Flowerbed& other) const;
};

// Функции для частей 2 и 3
std::set<std::string> getAllUniqueFlowers(const std::vector<Flowerbed>& flowerbeds);
std::vector<int> findFlowerbedsWithoutFlower(const std::vector<Flowerbed>& flowerbeds,
    const std::string& flower);
std::string findFlowerOnAllFlowerbeds(const std::vector<Flowerbed>& flowerbeds);
int countFlowerbedsWithExactFlowers(const std::vector<Flowerbed>& flowerbeds,
    int flowerCount);
void replaceFlowerInAll(std::vector<Flowerbed>& flowerbeds,
    const std::string& oldFlower,
    const std::string& newFlower);

#endif // FLOWERBED_H