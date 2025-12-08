#include <iostream>
#include <cstring>
#include <limits>
#include "RouteManager.h"

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void displayMenu() {
    std::cout << "\n=========== МЕНЮ УПРАВЛЕНИЯ МАРШРУТАМИ ===========" << std::endl;
    std::cout << "1. Добавить маршрут" << std::endl;
    std::cout << "2. Отобразить все маршруты" << std::endl;
    std::cout << "3. Найти маршруты по пункту" << std::endl;
    std::cout << "4. Показать количество маршрутов" << std::endl;
    std::cout << "5. Выход" << std::endl;
    std::cout << "=================================================" << std::endl;
    std::cout << "Выберите действие (1-5): ";
}

void addRoute(RouteManager& manager) {
    try {
        Route route;
        std::cin >> route;
        manager.addRoute(route);
        std::cout << "Маршрут успешно добавлен!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при добавлении маршрута: " << e.what() << std::endl;
        clearInputBuffer();
    }
}

void findRoutes(RouteManager& manager) {
    try {
        char point[100];
        std::cout << "Введите название пункта для поиска: ";
        std::cin >> point;
        
        manager.findRoutesByPoint(point);
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при поиске маршрутов: " << e.what() << std::endl;
        clearInputBuffer();
    }
}

int main() {
    std::cout << "=== ПРОГРАММА УПРАВЛЕНИЯ МАРШРУТАМИ ===" << std::endl;
    
    int routeCount;
    std::cout << "Введите количество маршрутов (рекомендуется 8): ";
    while (!(std::cin >> routeCount) || routeCount <= 0) {
        std::cout << "Ошибка! Введите положительное число: ";
        clearInputBuffer();
    }
    clearInputBuffer();
    
    RouteManager manager(routeCount);
    
    try {
        // Ввод начальных данных
        std::cout << "\n=== ВВОД НАЧАЛЬНЫХ ДАННЫХ ===" << std::endl;
        for (int i = 0; i < routeCount; i++) {
            std::cout << "\nМаршрут #" << (i + 1) << ":" << std::endl;
            addRoute(manager);
        }
        
        // Основное меню
        int choice;
        do {
            displayMenu(); 
            
            while (!(std::cin >> choice)) {
                std::cout << "Ошибка ввода! Введите число от 1 до 5: ";
                clearInputBuffer();
            }
            clearInputBuffer();
            
            switch (choice) {
                case 1:
                    addRoute(manager);
                    break;
                    
                case 2:
                    manager.displayAllRoutes();
                    break;
                    
                case 3:
                    findRoutes(manager);
                    break;
                    
                case 4:
                    std::cout << "\nТекущее количество маршрутов: " << manager.getCount() << std::endl;
                    std::cout << "Вместимость массива: " << manager.getCapacity() << std::endl;
                    break;
                    
                case 5:
                    std::cout << "Выход из программы..." << std::endl;
                    break;
                    
                default:
                    std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
            }
            
        } while (choice != 5);
        
    } catch (const std::exception& e) {
        std::cerr << "\nКритическая ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "Программа завершена. До свидания!" << std::endl;
    return 0;
}