#include <iostream>
#include <cstring>
#include <limits>
#include "RouteManager.h"
#include "TextProcessor.h"

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Функции для задачи 1 (Маршруты)
void runRouteManager() {
    std::cout << "\n=== ЗАДАЧА 1: УПРАВЛЕНИЕ МАРШРУТАМИ ===" << std::endl;
    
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
            
            Route route;
            std::cin >> route;
            manager.addRoute(route);
        }
        
        // Меню для работы с маршрутами
        int choice;
        do {
            std::cout << "\n=========== МЕНЮ МАРШРУТОВ ===========" << std::endl;
            std::cout << "1. Добавить маршрут" << std::endl;
            std::cout << "2. Отобразить все маршруты" << std::endl;
            std::cout << "3. Найти маршруты по пункту" << std::endl;
            std::cout << "4. Показать количество маршрутов" << std::endl;
            std::cout << "5. Вернуться в главное меню" << std::endl;
            std::cout << "=====================================" << std::endl;
            std::cout << "Выберите действие (1-5): ";
            
            while (!(std::cin >> choice)) {
                std::cout << "Ошибка ввода! Введите число от 1 до 5: ";
                clearInputBuffer();
            }
            clearInputBuffer();
            
            switch (choice) {
                case 1: {
                    Route route;
                    std::cin >> route;
                    manager.addRoute(route);
                    std::cout << "Маршрут успешно добавлен!" << std::endl;
                    break;
                }
                    
                case 2:
                    manager.displayAllRoutes();
                    break;
                    
                case 3: {
                    char point[100];
                    std::cout << "Введите название пункта для поиска: ";
                    std::cin >> point;
                    manager.findRoutesByPoint(point);
                    break;
                }
                    
                case 4:
                    std::cout << "\nТекущее количество маршрутов: " 
                              << manager.getCount() << std::endl;
                    std::cout << "Вместимость массива: " 
                              << manager.getCapacity() << std::endl;
                    break;
                    
                case 5:
                    std::cout << "Возврат в главное меню..." << std::endl;
                    break;
                    
                default:
                    std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
            }
            
        } while (choice != 5);
        
    } catch (const std::exception& e) {
        std::cerr << "\nОшибка в задаче 1: " << e.what() << std::endl;
        clearInputBuffer();
    }
}

// Функции для задачи 2 (Обработка текста)
void runTextProcessor() {
    std::cout << "\n=== ЗАДАЧА 2: ОБРАБОТКА ТЕКСТА ===" << std::endl;
    std::cout << "Программа выводит строки, не содержащие двузначные числа" << std::endl;
    
    TextProcessor processor;
    
    int choice;
    do {
        std::cout << "\n=========== МЕНЮ ОБРАБОТКИ ТЕКСТА ===========" << std::endl;
        std::cout << "1. Указать файл для обработки" << std::endl;
        std::cout << "2. Обработать текущий файл" << std::endl;
        std::cout << "3. Показать информацию о процессоре" << std::endl;
        std::cout << "4. Проверить строку на двузначные числа" << std::endl;
        std::cout << "5. Вернуться в главное меню" << std::endl;
        std::cout << "============================================" << std::endl;
        std::cout << "Выберите действие (1-5): ";
        
        while (!(std::cin >> choice)) {
            std::cout << "Ошибка ввода! Введите число от 1 до 5: ";
            clearInputBuffer();
        }
        clearInputBuffer();
        
        try {
            switch (choice) {
                case 1: {
                    std::cin >> processor;
                    std::cout << "Файл установлен: " << processor.getFilename() << std::endl;
                    break;
                }
                    
                case 2:
                    processor.processFile();
                    break;
                    
                case 3:
                    std::cout << processor << std::endl;
                    break;
                    
                case 4: {
                    char line[256];
                    std::cout << "Введите строку для проверки: ";
                    std::cin.getline(line, sizeof(line));
                    
                    if (TextProcessor::containsTwoDigitNumber(line)) {
                        std::cout << "Строка СОДЕРЖИТ двузначное число" << std::endl;
                    } else {
                        std::cout << "Строка НЕ содержит двузначных чисел" << std::endl;
                    }
                    break;
                }
                    
                case 5:
                    std::cout << "Возврат в главное меню..." << std::endl;
                    break;
                    
                default:
                    std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
        }
        
    } while (choice != 5);
}

// Главное меню
void mainMenu() {
    int choice;
    
    do {
        std::cout << "\n=========== ГЛАВНОЕ МЕНЮ ===========" << std::endl;
        std::cout << "1. Задача 1: Управление маршрутами" << std::endl;
        std::cout << "2. Задача 2: Обработка текста" << std::endl;
        std::cout << "3. Выход из программы" << std::endl;
        std::cout << "====================================" << std::endl;
        std::cout << "Выберите задачу (1-3): ";
        
        while (!(std::cin >> choice)) {
            std::cout << "Ошибка ввода! Введите число от 1 до 3: ";
            clearInputBuffer();
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                runRouteManager();
                break;
                
            case 2:
                runTextProcessor();
                break;
                
            case 3:
                std::cout << "Выход из программы..." << std::endl;
                break;
                
            default:
                std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
        }
        
    } while (choice != 3);
}

// Главная функция
int main() {
    std::cout << "================================================" << std::endl;
    std::cout << "    ЛАБОРАТОРНАЯ РАБОТА ПО ТЕХНОЛОГИИ" << std::endl;
    std::cout << "          ПРОГРАММИРОВАНИЯ НА C++" << std::endl;
    std::cout << "================================================" << std::endl;
    
    try {
        mainMenu();
    } catch (const std::exception& e) {
        std::cerr << "\nКритическая ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "\nПрограмма завершена. До свидания!" << std::endl;
    return 0;
}