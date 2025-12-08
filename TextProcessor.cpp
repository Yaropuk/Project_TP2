#include "TextProcessor.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>  // для isdigit()
#include <stdexcept>

// Конструктор без параметров
TextProcessor::TextProcessor() : filename(nullptr) {
    allocateAndCopy(filename, "input.txt");  // значение по умолчанию
    std::cout << "Вызван конструктор без параметров для TextProcessor" << std::endl;
}

// Конструктор с параметрами
TextProcessor::TextProcessor(const char* filename) {
    if (!filename || strlen(filename) == 0) {
        throw std::invalid_argument("Имя файла не может быть пустым");
    }
    allocateAndCopy(this->filename, filename);
    std::cout << "Вызван конструктор с параметрами для TextProcessor (файл: " 
              << filename << ")" << std::endl;
}

// Конструктор копирования
TextProcessor::TextProcessor(const TextProcessor& other) {
    allocateAndCopy(filename, other.filename);
    std::cout << "Вызван конструктор копирования для TextProcessor" << std::endl;
}

// Деструктор
TextProcessor::~TextProcessor() {
    clearMemory();
    std::cout << "Вызван деструктор для TextProcessor (файл: " 
              << filename << ")" << std::endl;
}

// Get-метод
const char* TextProcessor::getFilename() const {
    return filename;
}

// Set-метод
void TextProcessor::setFilename(const char* filename) {
    if (!filename || strlen(filename) == 0) {
        throw std::invalid_argument("Имя файла не может быть пустым");
    }
    delete[] this->filename;
    allocateAndCopy(this->filename, filename);
}

// Основной метод обработки файла
void TextProcessor::processFile() const {
    std::ifstream inputFile(filename);
    
    if (!inputFile.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + std::string(filename));
    }
    
    std::cout << "\n=== ОБРАБОТКА ФАЙЛА ===" << std::endl;
    std::cout << "Строки, не содержащие двузначные числа:" << std::endl;
    std::cout << "=========================================" << std::endl;
    
    char line[256];  // буфер для чтения строки
    int lineNumber = 0;
    int printedLines = 0;
    
    // Чтение файла построчно
    while (inputFile.getline(line, sizeof(line))) {
        lineNumber++;
        
        // Проверяем, содержит ли строка двузначное число
        if (!containsTwoDigitNumber(line)) {
            std::cout << "Строка " << lineNumber << ": " << line << std::endl;
            printedLines++;
        }
    }
    
    inputFile.close();
    
    if (printedLines == 0) {
        std::cout << "Все строки содержат двузначные числа или файл пуст." << std::endl;
    }
    
    std::cout << "=========================================" << std::endl;
    std::cout << "Обработка завершена. Выведено строк: " << printedLines << std::endl;
}

// Статический метод: проверка строки на наличие двузначных чисел
bool TextProcessor::containsTwoDigitNumber(const char* line) {
    if (!line || strlen(line) < 2) {
        return false;  // строка слишком короткая для двузначного числа
    }
    
    int length = strlen(line);
    
    // Проходим по строке, проверяя каждую позицию
    for (int i = 0; i < length - 1; i++) {
        // Если текущий символ - цифра
        if (isdigit(line[i])) {
            // Проверяем следующий символ
            if (isdigit(line[i + 1])) {
                // Проверяем, что это именно двузначное число (не часть большего числа)
                bool isStart = (i == 0) || !isdigit(line[i - 1]);
                bool isEnd = (i + 1 == length - 1) || !isdigit(line[i + 2]);
                
                if (isStart && isEnd) {
                    return true;  // нашли двузначное число
                }
                
                // Пропускаем остальные цифры этого числа
                while (i < length && isdigit(line[i])) {
                    i++;
                }
            }
        }
    }
    
    return false;  // двузначных чисел не найдено
}

// Оператор присваивания
TextProcessor& TextProcessor::operator=(const TextProcessor& other) {
    if (this != &other) {
        delete[] filename;
        allocateAndCopy(filename, other.filename);
    }
    return *this;
}

// Оператор вывода
std::ostream& operator<<(std::ostream& os, const TextProcessor& processor) {
    os << "TextProcessor[файл: " << processor.filename << "]";
    return os;
}

// Оператор ввода
std::istream& operator>>(std::istream& is, TextProcessor& processor) {
    char buffer[256];
    std::cout << "Введите имя файла для обработки: ";
    is >> buffer;
    processor.setFilename(buffer);
    return is;
}

// Вспомогательный метод: выделение памяти и копирование строки
void TextProcessor::allocateAndCopy(char*& dest, const char* src) {
    if (!src) {
        dest = new char[1];
        dest[0] = '\0';
    } else {
        dest = new char[strlen(src) + 1];
        strcpy(dest, src);
    }
}

// Вспомогательный метод: очистка памяти
void TextProcessor::clearMemory() {
    delete[] filename;
    filename = nullptr;
}