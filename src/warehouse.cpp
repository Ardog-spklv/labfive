#include "../include/warehouse.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <sstream>

using namespace std;

Warehouse::Warehouse() {
    // Инициализация всех ячеек как пустых
    char zonesList[] = {'A', 'B', 'V'};
    for (char zone : zonesList) {
        for (int shelf = 1; shelf <= SHELVES_PER_ZONE; ++shelf) {
            for (int section = 1; section <= SECTIONS; ++section) {
                for (int shelfLevel = 1; shelfLevel <= SHELVES_PER_SECTION; ++shelfLevel) {
                    storage[zone][shelf][section][shelfLevel] = Cell{"", 0};
                }
            }
        }
    }
}

bool Warehouse::parseAddress(const string& address, char& zone, int& shelf, int& section, int& shelfLevel) const {
    // Проверка длины: должно быть 5 символов (например: A1411)
    if (address.length() != 5) {
        return false;
    }
    
    zone = address[0];
    if (zone != 'A' && zone != 'B' && zone != 'V') {
        return false;
    }
    
    // Проверка что остальные символы - цифры
    for (int i = 1; i < 5; i++) {
        if (!isdigit(address[i])) {
            return false;
        }
    }
    
    // Извлекаем две цифры стеллажа (позиции 1 и 2)
    string shelfStr = address.substr(1, 2);
    shelf = stoi(shelfStr);
    if (shelf < 1 || shelf > SHELVES_PER_ZONE) {
        return false;
    }
    
    // Извлекаем одну цифру секции (позиция 3)
    string sectionStr = address.substr(3, 1);
    section = stoi(sectionStr);
    if (section < 1 || section > SECTIONS) {
        return false;
    }
    
    // Извлекаем одну цифру полки (позиция 4)
    string shelfLevelStr = address.substr(4, 1);
    shelfLevel = stoi(shelfLevelStr);
    if (shelfLevel < 1 || shelfLevel > SHELVES_PER_SECTION) {
        return false;
    }
    
    return true;
}

int Warehouse::getTotalCells() const {
    return ZONES * SHELVES_PER_ZONE * SECTIONS * SHELVES_PER_SECTION;
}

int Warehouse::getTotalCapacity() const {
    return getTotalCells() * getMaxCapacity();
}

int Warehouse::getOccupiedCellsCount() const {
    int count = 0;
    for (const auto& zonePair : storage) {
        for (const auto& shelfPair : zonePair.second) {
            for (const auto& sectionPair : shelfPair.second) {
                for (const auto& shelfLevelPair : sectionPair.second) {
                    if (!shelfLevelPair.second.isEmpty()) {
                        ++count;
                    }
                }
            }
        }
    }
    return count;
}

int Warehouse::getTotalUnits() const {
    int total = 0;
    for (const auto& zonePair : storage) {
        for (const auto& shelfPair : zonePair.second) {
            for (const auto& sectionPair : shelfPair.second) {
                for (const auto& shelfLevelPair : sectionPair.second) {
                    total += shelfLevelPair.second.quantity;
                }
            }
        }
    }
    return total;
}

bool Warehouse::addProduct(const string& productName, int quantity, const string& address) {
    if (quantity < 1) {
        cout << "Ошибка: Количество должно быть больше 0" << endl;
        return false;
    }
    
    if (quantity > getMaxCapacity()) {
        cout << "Ошибка: Превышена вместимость ячейки (максимум " << getMaxCapacity() << ")" << endl;
        return false;
    }
    
    char zone;
    int shelf, section, shelfLevel;
    if (!parseAddress(address, zone, shelf, section, shelfLevel)) {
        cout << "Ошибка: Неверный формат адреса. Пример правильного адреса: A0111 (зона A, стеллаж 01, секция 1, полка 1)" << endl;
        return false;
    }
    
    Cell& cell = storage[zone][shelf][section][shelfLevel];
    
    if (!cell.isEmpty() && cell.productName != productName) {
        cout << "Ошибка: Ячейка " << address << " занята товаром " << cell.productName << endl;
        return false;
    }
    
    if (cell.quantity + quantity > getMaxCapacity()) {
        cout << "Ошибка: Превышена вместимость ячейки (максимум " << getMaxCapacity() 
             << ", свободно: " << (getMaxCapacity() - cell.quantity) << ")" << endl;
        return false;
    }
    
    cell.productName = productName;
    cell.quantity += quantity;
    cout << "Добавлено " << quantity << " " << productName << " в " << address << endl;
    return true;
}

bool Warehouse::removeProduct(const string& productName, int quantity, const string& address) {
    if (quantity < 1) {
        cout << "Ошибка: Количество должно быть больше 0" << endl;
        return false;
    }
    
    char zone;
    int shelf, section, shelfLevel;
    if (!parseAddress(address, zone, shelf, section, shelfLevel)) {
        cout << "Ошибка: Неверный формат адреса. Пример правильного адреса: A0111" << endl;
        return false;
    }
    
    Cell& cell = storage[zone][shelf][section][shelfLevel];
    
    if (cell.isEmpty()) {
        cout << "Ошибка: Ячейка " << address << " пуста" << endl;
        return false;
    }
    
    if (cell.productName != productName) {
        cout << "Ошибка: Товар " << productName << " не найден в ячейке " << address 
             << " (находится " << cell.productName << ")" << endl;
        return false;
    }
    
    if (cell.quantity < quantity) {
        cout << "Ошибка: Недостаточно товаров для удаления (доступно: " << cell.quantity << ")" << endl;
        return false;
    }
    
    cell.quantity -= quantity;
    int remaining = cell.quantity;
    
    if (cell.quantity == 0) {
        cell.productName = "";
        cout << "Удалено " << quantity << " " << productName << " (ячейка освобождена)" << endl;
    } else {
        cout << "Удалено " << quantity << " " << productName << " (остаток: " << remaining << ")" << endl;
    }
    
    return true;
}

void Warehouse::printInfo() const {
    int totalUnits = getTotalUnits();
    int totalCapacity = getTotalCapacity();
    double overallLoad = (totalCapacity > 0) ? (100.0 * totalUnits / totalCapacity) : 0.0;
    
    cout << fixed << setprecision(2);
    cout << "\n=== ИНФОРМАЦИЯ О СКЛАДЕ ===\n";
    cout << "Загруженность склада: " << overallLoad << " %\n";
    
    // Статистика по зонам
    cout << "\n--- Загруженность по зонам ---\n";
    char zonesList[] = {'A', 'B', 'V'};
    
    for (char zone : zonesList) {
        int zoneUnits = 0;
        int zoneCapacity = SHELVES_PER_ZONE * SECTIONS * SHELVES_PER_SECTION * getMaxCapacity();
        
        // Проверяем, существует ли зона в storage
        if (storage.find(zone) != storage.end()) {
            for (const auto& shelfPair : storage.at(zone)) {
                for (const auto& sectionPair : shelfPair.second) {
                    for (const auto& shelfLevelPair : sectionPair.second) {
                        zoneUnits += shelfLevelPair.second.quantity;
                    }
                }
            }
        }
        
        double zoneLoad = (zoneCapacity > 0) ? (100.0 * zoneUnits / zoneCapacity) : 0.0;
        cout << "Зона " << zone << ": " << zoneLoad << " % (занято " << zoneUnits 
             << " из " << zoneCapacity << " ед.)\n";
    }
    
    // Заполненные ячейки
    cout << "\n--- Заполненные ячейки ---\n";
    bool hasOccupied = false;
    
    for (const auto& zonePair : storage) {
        for (const auto& shelfPair : zonePair.second) {
            for (const auto& sectionPair : shelfPair.second) {
                for (const auto& shelfLevelPair : sectionPair.second) {
                    const Cell& cell = shelfLevelPair.second;
                    if (!cell.isEmpty()) {
                        hasOccupied = true;
                        string address = string(1, zonePair.first) + 
                                        (shelfPair.first < 10 ? "0" + to_string(shelfPair.first) : to_string(shelfPair.first)) +
                                        to_string(sectionPair.first) +
                                        to_string(shelfLevelPair.first);
                        cout << address << ": " << cell.productName << " (" << cell.quantity << ")\n";
                    }
                }
            }
        }
    }
    
    if (!hasOccupied) {
        cout << "Нет заполненных ячеек\n";
    }
    
    // Пустые ячейки
    cout << "\n--- Пустые ячейки ---\n";
    vector<string> emptyAddresses;
    int emptyCount = 0;
    const int MAX_DISPLAY = 20;
    
    for (const auto& zonePair : storage) {
        for (const auto& shelfPair : zonePair.second) {
            for (const auto& sectionPair : shelfPair.second) {
                for (const auto& shelfLevelPair : sectionPair.second) {
                    if (shelfLevelPair.second.isEmpty()) {
                        emptyCount++;
                        if (emptyAddresses.size() < MAX_DISPLAY) {
                            string address = string(1, zonePair.first) + 
                                            (shelfPair.first < 10 ? "0" + to_string(shelfPair.first) : to_string(shelfPair.first)) +
                                            to_string(sectionPair.first) +
                                            to_string(shelfLevelPair.first);
                            emptyAddresses.push_back(address);
                        }
                    }
                }
            }
        }
    }
    
    if (emptyCount > 0) {
        for (size_t i = 0; i < emptyAddresses.size(); ++i) {
            cout << emptyAddresses[i];
            if (i < emptyAddresses.size() - 1) cout << ", ";
        }
        if (emptyCount > MAX_DISPLAY) {
            cout << " ... и ещё " << (emptyCount - MAX_DISPLAY) << " ячеек";
        }
        cout << "\nВсего пустых ячеек: " << emptyCount;
    } else {
        cout << "Нет пустых ячеек";
    }
    cout << "\n";
}
