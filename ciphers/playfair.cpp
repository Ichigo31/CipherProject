#include "playfair.h"
#include <set>
#include <random>
#include <algorithm>
#include <functional>

using namespace std;

// Создание таблицы 16x16 на основе ключа
static vector<vector<uint8_t>> createPlayfairTable(const string& key) {
    vector<vector<uint8_t>> table(16, vector<uint8_t>(16));
    set<uint8_t> used;
    int row = 0, col = 0;
    
    // 1. Заполняем таблицу уникальными байтами из ключа
    for (char c : key) {
        uint8_t uc = static_cast<uint8_t>(c);
        if (used.find(uc) == used.end() && row < 16) {
            table[row][col] = uc;
            used.insert(uc);
            col++;
            if (col == 16) {
                col = 0;
                row++;
            }
        }
    }
    
    // 2. Заполняем оставшимися байтами (0-255)
    for (unsigned int i = 0; i < 256; ++i) {
        uint8_t c = static_cast<uint8_t>(i);
        if (used.find(c) == used.end() && row < 16) {
            table[row][col] = c;
            used.insert(c);
            col++;
            if (col == 16) {
                col = 0;
                row++;
            }
        }
    }
    
    return table;
}

// Поиск позиции байта в таблице
static pair<int, int> findPosition(const vector<vector<uint8_t>>& table, uint8_t byte) {
    for (int i = 0; i < 16; ++i) {
        for (int j = 0; j < 16; ++j) {
            if (table[i][j] == byte) {
                return {i, j};
            }
        }
    }
    throw runtime_error("Байт не найден в таблице Плейфера");
}

bool playfairValidateKey(const string& key) {
    return !key.empty();
}

void playfairEncrypt(const uint8_t* input, uint8_t* output, size_t size, const string& key) {
    if (!playfairValidateKey(key)) {
        throw invalid_argument("Неверный ключ для шифра Плейфера");
    }
    
    auto table = createPlayfairTable(key);
    
    // Обрабатываем по парам байтов
    for (size_t i = 0; i < size; i += 2) {
        uint8_t b1 = input[i];
        uint8_t b2 = (i + 1 < size) ? input[i + 1] : 0; // padding если нечётное
        
        auto [r1, c1] = findPosition(table, b1);
        auto [r2, c2] = findPosition(table, b2);
        
        if (r1 == r2) {
            // Одна строка: сдвиг вправо
            output[i] = table[r1][(c1 + 1) % 16];
            output[i + 1] = table[r2][(c2 + 1) % 16];
        } else if (c1 == c2) {
            // Один столбец: сдвиг вниз
            output[i] = table[(r1 + 1) % 16][c1];
            output[i + 1] = table[(r2 + 1) % 16][c2];
        } else {
            // Прямоугольник: обмен столбцами
            output[i] = table[r1][c2];
            output[i + 1] = table[r2][c1];
        }
    }
}

void playfairDecrypt(const uint8_t* input, uint8_t* output, size_t size, const string& key) {
    if (!playfairValidateKey(key)) {
        throw invalid_argument("Неверный ключ для шифра Плейфера");
    }
    
    if (size % 2 != 0) {
        throw invalid_argument("Размер зашифрованных данных должен быть чётным");
    }
    
    auto table = createPlayfairTable(key);
    
    // Обрабатываем по парам байтов
    for (size_t i = 0; i < size; i += 2) {
        uint8_t b1 = input[i];
        uint8_t b2 = input[i + 1];
        
        auto [r1, c1] = findPosition(table, b1);
        auto [r2, c2] = findPosition(table, b2);
        
        if (r1 == r2) {
            // Одна строка: сдвиг влево
            output[i] = table[r1][(c1 - 1 + 16) % 16];
            output[i + 1] = table[r2][(c2 - 1 + 16) % 16];
        } else if (c1 == c2) {
            // Один столбец: сдвиг вверх
            output[i] = table[(r1 - 1 + 16) % 16][c1];
            output[i + 1] = table[(r2 - 1 + 16) % 16][c2];
        } else {
            // Прямоугольник: обмен столбцами
            output[i] = table[r1][c2];
            output[i + 1] = table[r2][c1];
        }
    }
}

string playfairGenerateKey() {
    random_device rd;
    mt19937 gen(rd());
    
    // Генерируем случайную строку из 8-16 символов
    uniform_int_distribution<> lenDis(8, 16);
    int length = lenDis(gen);
    
    uniform_int_distribution<> charDis(33, 126); // Печатные ASCII символы
    string key;
    for (int i = 0; i < length; i++) {
        key += static_cast<char>(charDis(gen));
    }
    
    return key;
}
