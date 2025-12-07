#ifndef ROUTE_H
#define ROUTE_H

#include <iostream>
#include <cstring>
#include <stdexcept>

class Route {
private:
    char* startPoint;
    char* endPoint;
    int routeNumber;

public:
    // Конструкторы
    Route(); // без параметров
    Route(const char* start, const char* end, int number); // с параметрами
    Route(const Route& other); // копирования
    ~Route(); // деструктор

    // Get методы
    const char* getStartPoint() const;
    const char* getEndPoint() const;
    int getRouteNumber() const;

    // Set методы
    void setStartPoint(const char* start);
    void setEndPoint(const char* end);
    void setRouteNumber(int number);

    // Перегрузка операторов
    Route& operator=(const Route& other);
    bool operator<(const Route& other) const;
    bool operator==(const Route& other) const;

    // Дружественные функции для ввода/вывода
    friend std::ostream& operator<<(std::ostream& os, const Route& route);
    friend std::istream& operator>>(std::istream& is, Route& route);

    // Методы для работы со строками
    void display() const;
    bool containsPoint(const char* point) const;

private:
    void clearMemory();
    void allocateAndCopy(char*& dest, const char* src);
};

#endif // ROUTE_H