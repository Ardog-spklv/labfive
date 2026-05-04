#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <string>
#include <map>
#include <vector>

using namespace std;

// Структура для хранения информации о товаре в ячейке
struct Cell {
    string productName;
    int quantity;
    bool isEmpty() const { return quantity == 0; }
};

// Класс для управления складом
class Warehouse {
private:
    // Конфигурация склада (вариант 8)
    const int ZONES = 3;                // A, B, V
    const int SHELVES_PER_ZONE = 14;    // от 1 до 14
    const int SECTIONS = 4;             // от 1 до 4
    const int SHELVES_PER_SECTION = 8;  // от 1 до 8
    
    // Контейнер: зона -> стеллаж -> секция -> полка -> ячейка
    map<char, map<int, map<int, map<int, Cell>>>> storage;
    
    // Вспомогательные методы
    bool parseAddress(const string& address, char& zone, int& shelf, int& section, int& shelfLevel) const;
    int getMaxCapacity() const { return 10; }
    int getTotalCells() const;
    int getTotalCapacity() const;
    
public:
    Warehouse();
    
    bool addProduct(const string& productName, int quantity, const string& address);
    bool removeProduct(const string& productName, int quantity, const string& address);
    void printInfo() const;
    int getOccupiedCellsCount() const;
    int getTotalUnits() const;
};

#endif // WAREHOUSE_H
