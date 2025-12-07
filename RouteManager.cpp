#include "RouteManager.h"
#include <iostream>
#include <cstring>
#include <stdexcept>

// Конструктор без параметров
RouteManager::RouteManager() : capacity(10), count(0) {
    routes = new Route[capacity];
    std::cout << "Вызван конструктор без параметров для RouteManager" << std::endl;
}

// Конструктор с параметрами
RouteManager::RouteManager(int initialCapacity) : capacity(initialCapacity > 0 ? initialCapacity : 10), count(0) {
    if (initialCapacity <= 0) {
        throw std::invalid_argument("Вместимость должна быть положительным числом");
    }
    routes = new Route[capacity];
    std::cout << "Вызван конструктор с параметрами для RouteManager (емкость: " 
              << capacity << ")" << std::endl;
}

// Конструктор копирования
RouteManager::RouteManager(const RouteManager& other) : capacity(other.capacity), count(other.count) {
    routes = new Route[capacity];
    for (int i = 0; i < count; i++) {
        routes[i] = other.routes[i];
    }
    std::cout << "Вызван конструктор копирования для RouteManager" << std::endl;
}

// Деструктор
RouteManager::~RouteManager() {
    delete[] routes;
    std::cout << "Вызван деструктор для RouteManager" << std::endl;
}

// Добавление маршрута
void RouteManager::addRoute(const Route& route) {
    resizeIfNeeded();
    routes[count] = route;
    count++;
    sortRoutes(); // Поддерживаем упорядоченность
}

// Сортировка маршрутов по номеру
void RouteManager::sortRoutes() {
    insertionSort();
}

// Вывод всех маршрутов
void RouteManager::displayAllRoutes() const {
    if (count == 0) {
        std::cout << "Нет маршрутов для отображения." << std::endl;
        return;
    }
    
    std::cout << "\n=== Список всех маршрутов ===" << std::endl;
    for (int i = 0; i < count; i++) {
        std::cout << i + 1 << ". " << routes[i] << std::endl;
    }
    std::cout << "============================\n" << std::endl;
}

// Поиск маршрутов по пункту
void RouteManager::findRoutesByPoint(const char* point) const {
    if (!point || strlen(point) == 0) {
        throw std::invalid_argument("Название пункта не может быть пустым");
    }
    
    bool found = false;
    std::cout << "\n=== Маршруты, проходящие через пункт '" << point << "' ===" << std::endl;
    
    for (int i = 0; i < count; i++) {
        if (routes[i].containsPoint(point)) {
            std::cout << routes[i] << std::endl;
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "Маршрутов, проходящих через указанный пункт, не найдено." << std::endl;
    }
    std::cout << "===========================================\n" << std::endl;
}

// Get методы
int RouteManager::getCount() const {
    return count;
}

int RouteManager::getCapacity() const {
    return capacity;
}

// Оператор присваивания
RouteManager& RouteManager::operator=(const RouteManager& other) {
    if (this != &other) {
        delete[] routes;
        
        capacity = other.capacity;
        count = other.count;
        routes = new Route[capacity];
        
        for (int i = 0; i < count; i++) {
            routes[i] = other.routes[i];
        }
    }
    return *this;
}

// Оператор доступа по индексу
Route& RouteManager::operator[](int index) {
    if (index < 0 || index >= count) {
        throw std::out_of_range("Индекс выходит за пределы массива маршрутов");
    }
    return routes[index];
}

// Константный оператор доступа по индексу
const Route& RouteManager::operator[](int index) const {
    if (index < 0 || index >= count) {
        throw std::out_of_range("Индекс выходит за пределы массива маршрутов");
    }
    return routes[index];
}

// Вспомогательные методы
void RouteManager::resizeIfNeeded() {
    if (count >= capacity) {
        int newCapacity = capacity * 2;
        Route* newRoutes = new Route[newCapacity];
        
        for (int i = 0; i < count; i++) {
            newRoutes[i] = routes[i];
        }
        
        delete[] routes;
        routes = newRoutes;
        capacity = newCapacity;
    }
}

// Сортировка вставками
void RouteManager::insertionSort() {
    for (int i = 1; i < count; i++) {
        Route key = routes[i];
        int j = i - 1;
        
        while (j >= 0 && key < routes[j]) {
            routes[j + 1] = routes[j];
            j--;
        }
        routes[j + 1] = key;
    }
}

void RouteManager::swapRoutes(Route& a, Route& b) {
    Route temp = a;
    a = b;
    b = temp;
}