#ifndef CAESAR_H
#define CAESAR_H

#include "../include/common.h"

// Валидация ключа для Цезаря (только цифры 0-255)
bool caesarValidateKey(const std::string& key);

// Шифрование данных шифром Цезаря
void caesarEncrypt(const uint8_t* input, uint8_t* output, size_t size, const std::string& key);

// Дешифрование данных шифром Цезаря
void caesarDecrypt(const uint8_t* input, uint8_t* output, size_t size, const std::string& key);

// Генерация случайного ключа для Цезаря
std::string caesarGenerateKey();

#endif // CAESAR_H
