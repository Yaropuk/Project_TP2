#ifndef ROUTE_H          // Защита от повторного включения заголовочного файла
#define ROUTE_H          // Определяем макрос ROUTE_H

#include <iostream>      // Для ввода/вывода
#include <cstring>       // Для работы со строками C-style (strcpy, strlen)
#include <stdexcept>     // Для стандартных исключений

class Route {
private:
    // Приватные поля класса
    char* startPoint;    // Динамически выделенная строка для начального пункта
    char* endPoint;      // Динамически выделенная строка для конечного пункта
    int routeNumber;     // Номер маршрута (простое целое число)

public:
    // === КОНСТРУКТОРЫ И ДЕСТРУКТОР ===
    Route();                              // Конструктор без параметров
    Route(const char* start,              // Конструктор с параметрами
          const char* end, 
          int number);
    Route(const Route& other);            // Конструктор копирования
    ~Route();                             // Деструктор (очищает память)

    // === GET-МЕТОДЫ (доступ к полям только для чтения) ===
    const char* getStartPoint() const;    // Получить начальный пункт
    const char* getEndPoint() const;      // Получить конечный пункт
    int getRouteNumber() const;           // Получить номер маршрута

    // === SET-МЕТОДЫ (установка значений с проверками) ===
    void setStartPoint(const char* start); // Установить начальный пункт
    void setEndPoint(const char* end);     // Установить конечный пункт
    void setRouteNumber(int number);       // Установить номер маршрута

    // === ПЕРЕГРУЗКА ОПЕРАТОРОВ ===
    Route& operator=(const Route& other);  // Оператор присваивания
    bool operator<(const Route& other) const;  // Для сортировки по номеру
    bool operator==(const Route& other) const; // Для сравнения маршрутов

    // === ДРУЖЕСТВЕННЫЕ ФУНКЦИИ (могут обращаться к приватным полям) ===
    friend std::ostream& operator<<(std::ostream& os, const Route& route); // Вывод
    friend std::istream& operator>>(std::istream& is, Route& route);       // Ввод

    // === ПУБЛИЧНЫЕ МЕТОДЫ ДЛЯ РАБОТЫ С КЛАССОМ ===
    void display() const;                  // Отобразить информацию о маршруте
    bool containsPoint(const char* point) const; // Проверить наличие пункта

private:
    // === ПРИВАТНЫЕ ВСПОМОГАТЕЛЬНЫЕ МЕТОДЫ ===
    void clearMemory();                    // Очистка динамически выделенной памяти
    void allocateAndCopy(char*& dest, const char* src); // Выделение и копирование строки
};

#endif // ROUTE_H         // Конец защиты заголовочного файла