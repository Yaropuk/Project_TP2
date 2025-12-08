#ifndef TEXTPROCESSOR_H
#define TEXTPROCESSOR_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <stdexcept>

class TextProcessor {
private:
    char* filename;  // Имя файла для обработки
    
public:
    // Конструкторы
    TextProcessor();  // без параметров
    TextProcessor(const char* filename);  // с параметрами
    TextProcessor(const TextProcessor& other);  // копирования
    ~TextProcessor();  // деструктор
    
    // Get/Set методы
    const char* getFilename() const;
    void setFilename(const char* filename);
    
    // Основной метод для обработки текста
    void processFile() const;
    
    // Статический метод для проверки строки
    static bool containsTwoDigitNumber(const char* line);
    
    // Перегрузка операторов
    TextProcessor& operator=(const TextProcessor& other);
    friend std::ostream& operator<<(std::ostream& os, const TextProcessor& processor);
    friend std::istream& operator>>(std::istream& is, TextProcessor& processor);
    
private:
    // Вспомогательные методы
    void allocateAndCopy(char*& dest, const char* src);
    void clearMemory();
};

#endif // TEXTPROCESSOR_H