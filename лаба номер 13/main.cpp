#include "flowerbed.h"
#include <iostream>
#include <vector>
#include <list>
#include <set>

using std::cout;
using std::cerr;
using std::string;
using std::vector;
using std::list;
using std::set;
using std::exception;

// Тестовые данные для частей 2 и 3
vector<Flowerbed> createTestData() {
    return {
        Flowerbed(1, "круг", {"роза", "тюльпан", "нарцисс"}),
        Flowerbed(2, "квадрат", {"роза", "лилия", "пион"}),
        Flowerbed(3, "круг", {"тюльпан", "нарцисс", "гиацинт"}),
        Flowerbed(4, "прямоугольник", {"роза", "тюльпан", "лилия"}),
        Flowerbed(5, "квадрат", {"нарцисс", "гиацинт", "крокус"}),
        Flowerbed(6, "овал", {"роза", "пион", "орхидея"}),
        Flowerbed(7, "круг", {"роза", "тюльпан", "нарцисс", "гиацинт"}),
        Flowerbed(8, "квадрат", {"роза", "лилия"}),
        Flowerbed(9, "треугольник", {"тюльпан", "нарцисс"}),
        Flowerbed(10, "круг", {"лилия", "пион"})
    };
}



int main() {
    setlocale(LC_ALL, "RUS");

    cout << "ЛАБОРАТОРНАЯ РАБОТА: ОБРАБОТКА ДАННЫХ О КЛУМБАХ\n";
 

    try {
        cout << "ЧАСТЬ 1: ЧТЕНИЕ И СОРТИРОВКА ДАННЫХ ИЗ ФАЙЛА\n";

        // Чтение данных из файла
        vector<Flowerbed> flowerbeds = Flowerbed::readFromFile("DATA.TXT");

        // Сортировка данных
        Flowerbed::sortFlowerbeds(flowerbeds);

        // Вывод отсортированных данных
        cout << "\nОтсортированные клумбы:\n";
        for (const auto& flowerbed : flowerbeds) {
            flowerbed.printInfo();
        }

        cout << "\n\nЧАСТЬ 2: РАБОТА С АССОЦИАТИВНЫМИ КОНТЕЙНЕРАМИ\n";

        // Создание тестовых данных
        vector<Flowerbed> testFlowerbeds = createTestData();

        // 1. Вывод всех видов цветов без повторов
        cout << "\n1. Все виды цветов (без повторов):\n";
        set<string> uniqueFlowers = getAllUniqueFlowers(testFlowerbeds);
        for (const auto& flower : uniqueFlowers) {
            cout << "- " << flower << '\n';
        }

        // 2. Поиск клумб без заданного цветка
        cout << "\n2. Клумбы без цветка 'роза':\n";
        vector<int> withoutRose = findFlowerbedsWithoutFlower(testFlowerbeds, "роза");
        if (withoutRose.empty()) {
            cout << "Нет таких клумб!\n";
        }
        else {
            for (int num : withoutRose) {
                cout << "Клумба номер: " << num << '\n';
            }
        }

        // 3. Поиск цветка, растущего на всех клумбах
        cout << "\n3. Цветок, растущий на всех клумбах:\n";
        string commonFlower = findFlowerOnAllFlowerbeds(testFlowerbeds);
        if (commonFlower.empty()) {
            cout << "Нет цветка, растущего на всех клумбах!\n";
        }
        else {
            cout << commonFlower << '\n';
        }

        cout << "\n\nЧАСТЬ 3: СТАНДАРТНЫЕ АЛГОРИТМЫ\n";

        // 1. Подсчет числа клумб с заданным количеством цветов
        cout << "\n1. Клумбы с определенным количеством цветов:\n";
        for (int i = 1; i <= 5; ++i) {
            int count = countFlowerbedsWithExactFlowers(testFlowerbeds, i);
            cout << "Клумбы с " << i << " цветами: " << count << '\n';
        }

        // 2. Замена указанного цветка на другой
        cout << "\n2. Замена цветка 'роза' на 'ромашка':\n";
        cout << "До замены: \n";
        for (const auto& flowerbed : testFlowerbeds) {
            cout << "Клумба номер " << flowerbed.getNumber() << ": ";
            for (const auto& flower : flowerbed.getFlowers()) {
                cout << flower << " ";
            }
            cout << '\n';
        }

        replaceFlowerInAll(testFlowerbeds, "роза", "ромашка");

        cout << "\nПосле замены: \n";
        for (const auto& flowerbed : testFlowerbeds) {
            cout << "Клумба номер " << flowerbed.getNumber() << ": ";
            for (const auto& flower : flowerbed.getFlowers()) {
                cout << flower << " ";
            }
            cout << '\n';
        }

        // ДОПОЛНИТЕЛЬНЫЕ ПРОВЕРКИ 
        cout << "\n\nДОПОЛНИТЕЛЬНЫЕ ПРОВЕРКИ:\n";

        // Проверка игнорирования регистра
        cout << "\nПроверка игнорирования регистра:\n";
        Flowerbed testBed(99, "КРУГ", { "РОЗА", "Тюльпан", "нарцисс" });
        cout << "Создана клумба с разным регистром\n";
        cout << "Форма (должна быть 'круг'): " << testBed.getShape() << "\n";
        cout << "Есть ли 'роза'? " << (testBed.hasFlower("РОЗА") ? "Да" : "Нет") << '\n';
        cout << "Есть ли 'РоЗа'? " << (testBed.hasFlower("РоЗа") ? "Да" : "Нет") << '\n';

    }
    catch (const exception& e) {
        cerr << "\nОШИБКА: " << e.what() << '\n';
        return 1;
    }
    cout << "ПРОГРАММА УСПЕШНО ЗАВЕРШЕНА!\n";

    return 0;
}