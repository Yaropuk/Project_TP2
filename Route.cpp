#include "Route.h"
#include <iostream>
#include <cstring>
#include <stdexcept>

// Конструктор без параметров
Route::Route() : startPoint(nullptr), endPoint(nullptr), routeNumber(0) {
    allocateAndCopy(startPoint, "");
    allocateAndCopy(endPoint, "");
    std::cout << "Вызван конструктор без параметров для объекта Route" << std::endl;
}

// Конструктор с параметрами
Route::Route(const char* start, const char* end, int number) : routeNumber(number) {
    if (number <= 0) {
        throw std::invalid_argument("Номер маршрута должен быть положительным числом");
    }
    allocateAndCopy(startPoint, start);
    allocateAndCopy(endPoint, end);
    std::cout << "Вызван конструктор с параметрами для объекта Route (номер: " 
              << routeNumber << ")" << std::endl;
}

// Конструктор копирования
Route::Route(const Route& other) : routeNumber(other.routeNumber) {
    allocateAndCopy(startPoint, other.startPoint);
    allocateAndCopy(endPoint, other.endPoint);
    std::cout << "Вызван конструктор копирования для объекта Route (номер: " 
              << routeNumber << ")" << std::endl;
}

// Деструктор
Route::~Route() {
    clearMemory();
    std::cout << "Вызван деструктор для объекта Route (номер: " 
              << routeNumber << ")" << std::endl;
}

// Get методы
const char* Route::getStartPoint() const {
    return startPoint;
}

const char* Route::getEndPoint() const {
    return endPoint;
}

int Route::getRouteNumber() const {
    return routeNumber;
}

// Set методы
void Route::setStartPoint(const char* start) {
    if (!start) {
        throw std::invalid_argument("Название начального пункта не может быть nullptr");
    }
    delete[] startPoint;
    allocateAndCopy(startPoint, start);
}

void Route::setEndPoint(const char* end) {
    if (!end) {
        throw std::invalid_argument("Название конечного пункта не может быть nullptr");
    }
    delete[] endPoint;
    allocateAndCopy(endPoint, end);
}

void Route::setRouteNumber(int number) {
    if (number <= 0) {
        throw std::invalid_argument("Номер маршрута должен быть положительным числом");
    }
    routeNumber = number;
}

// Оператор присваивания
Route& Route::operator=(const Route& other) {
    if (this != &other) {
        routeNumber = other.routeNumber;
        delete[] startPoint;
        delete[] endPoint;
        allocateAndCopy(startPoint, other.startPoint);
        allocateAndCopy(endPoint, other.endPoint);
    }
    return *this;
}

// Оператор сравнения (для сортировки)
bool Route::operator<(const Route& other) const {
    return routeNumber < other.routeNumber;
}

// Оператор равенства
bool Route::operator==(const Route& other) const {
    return routeNumber == other.routeNumber &&
           strcmp(startPoint, other.startPoint) == 0 &&
           strcmp(endPoint, other.endPoint) == 0;
}

// Вывод в поток
std::ostream& operator<<(std::ostream& os, const Route& route) {
    os << "Маршрут №" << route.routeNumber 
       << ": " << route.startPoint << " -> " << route.endPoint;
    return os;
}

// Ввод из потока
std::istream& operator>>(std::istream& is, Route& route) {
    char buffer[100];
    
    std::cout << "Введите название начального пункта: ";
    is >> buffer;
    route.setStartPoint(buffer);
    
    std::cout << "Введите название конечного пункта: ";
    is >> buffer;
    route.setEndPoint(buffer);
    
    std::cout << "Введите номер маршрута: ";
    int number;
    is >> number;
    route.setRouteNumber(number);
    
    return is;
}

// Отображение информации о маршруте
void Route::display() const {
    std::cout << *this << std::endl;
}

// Проверка содержит ли маршрут указанный пункт
bool Route::containsPoint(const char* point) const {
    if (!point) return false;
    return strcmp(startPoint, point) == 0 || strcmp(endPoint, point) == 0;
}

// Вспомогательная функция для выделения памяти и копирования строк
void Route::allocateAndCopy(char*& dest, const char* src) {
    if (!src) {
        dest = new char[1];
        dest[0] = '\0';
    } else {
        dest = new char[strlen(src) + 1];
        strcpy(dest, src);
    }
}

// Очистка памяти
void Route::clearMemory() {
    delete[] startPoint;
    delete[] endPoint;
    startPoint = nullptr;
    endPoint = nullptr;
}