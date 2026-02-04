#ifndef PLAYFAIR_H
#define PLAYFAIR_H

#include "../include/common.h"

// Валидация ключа для Плейфера (любая непустая строка)
bool playfairValidateKey(const std::string& key);

// Шифрование данных шифром Плейфера
void playfairEncrypt(const uint8_t* input, uint8_t* output, size_t size, const std::string& key);

// Дешифрование данных шифром Плейфера
void playfairDecrypt(const uint8_t* input, uint8_t* output, size_t size, const std::string& key);

// Генерация случайного ключа для Плейфера
std::string playfairGenerateKey();

#endif // PLAYFAIR_H
