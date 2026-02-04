#include "caesar.h"
#include <random>
#include <cctype>

using namespace std;

bool caesarValidateKey(const string& key) {
    if (key.empty()) return false;
    
    // Проверяем, что все символы - цифры
    for (char c : key) {
        if (!isdigit(c)) return false;
    }
    
    // Проверяем диапазон 0-255
    try {
        int shift = stoi(key);
        return shift >= 0 && shift <= 255;
    } catch (...) {
        return false;
    }
}

void caesarEncrypt(const uint8_t* input, uint8_t* output, size_t size, const string& key) {
    if (!caesarValidateKey(key)) {
        throw invalid_argument("Неверный ключ для шифра Цезаря");
    }
    
    int shift = stoi(key) % 256;
    
    for (size_t i = 0; i < size; i++) {
        output[i] = static_cast<uint8_t>((input[i] + shift) % 256);
    }
}

void caesarDecrypt(const uint8_t* input, uint8_t* output, size_t size, const string& key) {
    if (!caesarValidateKey(key)) {
        throw invalid_argument("Неверный ключ для шифра Цезаря");
    }
    
    int shift = stoi(key) % 256;
    
    for (size_t i = 0; i < size; i++) {
        output[i] = static_cast<uint8_t>((input[i] - shift + 256) % 256);
    }
}

string caesarGenerateKey() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 255);
    return to_string(dis(gen));
}
