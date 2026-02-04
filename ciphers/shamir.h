#ifndef SHAMIR_H
#define SHAMIR_H

#include "../include/common.h"

// Структура для хранения ключей Шамира
struct ShamirKeys {
    int64_t p;   // Простое число (модуль)
    int64_t c;   // Закрытый ключ (шифрование)
    int64_t d;   // Закрытый ключ (дешифрование)
};

// Генерация ключей для участника
ShamirKeys shamirGenerateKeys(int64_t p);

// Интерактивный протокол обмена ключами (два терминала)
std::string shamirInteractiveExchange();

// Сохранение ключа в файл
void shamirSaveKeyToFile(const std::string& key, const std::string& filename);

#endif // SHAMIR_H
