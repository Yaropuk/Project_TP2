#ifndef ROUTEMANAGER_H
#define ROUTEMANAGER_H

#include "Route.h"

class RouteManager {
private:
    Route* routes;
    int capacity;
    int count;

public:
    // Конструкторы
    RouteManager();
    RouteManager(int initialCapacity);
    RouteManager(const RouteManager& other);
    ~RouteManager();

    // Методы управления массивом маршрутов
    void addRoute(const Route& route);
    void sortRoutes();
    void displayAllRoutes() const;
    void findRoutesByPoint(const char* point) const;

    // Get методы
    int getCount() const;
    int getCapacity() const;

    // Операторы
    RouteManager& operator=(const RouteManager& other);
    Route& operator[](int index);
    const Route& operator[](int index) const;

private:
    void resizeIfNeeded();
    void insertionSort();
    void swapRoutes(Route& a, Route& b);
};

#endif // ROUTEMANAGER_H