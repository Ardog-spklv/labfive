#include "../include/warehouse.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    Warehouse warehouse;
    string command;
    
    cout << "Система учета товаров на складе (Вариант 8)\n";
    cout << "Команды: ADD <товар> <количество> <адрес>\n";
    cout << "         REMOVE <товар> <количество> <адрес>\n";
    cout << "         INFO\n";
    cout << "         EXIT\n\n";
    
    while (true) {
        cout << ">>> ";
        getline(cin, command);
        
        if (command.empty()) continue;
        
        istringstream iss(command);
        string cmd;
        iss >> cmd;
        
        if (cmd == "EXIT" || cmd == "exit") {
            cout << "Программа завершена.\n";
            break;
        }
        else if (cmd == "ADD" || cmd == "add") {
            string productName;
            int quantity;
            string address;
            
            iss >> productName >> quantity >> address;
            
            if (productName.empty() || quantity <= 0 || address.empty()) {
                cout << "Ошибка: Неверный формат команды. Использование: ADD <товар> <количество> <адрес>\n";
                continue;
            }
            
            warehouse.addProduct(productName, quantity, address);
        }
        else if (cmd == "REMOVE" || cmd == "remove") {
            string productName;
            int quantity;
            string address;
            
            iss >> productName >> quantity >> address;
            
            if (productName.empty() || quantity <= 0 || address.empty()) {
                cout << "Ошибка: Неверный формат команды. Использование: REMOVE <товар> <количество> <адрес>\n";
                continue;
            }
            
            warehouse.removeProduct(productName, quantity, address);
        }
        else if (cmd == "INFO" || cmd == "info") {
            warehouse.printInfo();
        }
        else {
            cout << "Неизвестная команда. Доступные команды: ADD, REMOVE, INFO, EXIT\n";
        }
    }
    
    return 0;
}
