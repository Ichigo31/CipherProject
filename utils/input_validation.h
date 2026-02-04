#ifndef INPUT_VALIDATION_H
#define INPUT_VALIDATION_H

#include "../include/common.h"

// Получить валидное целое число в диапазоне
int getValidInt(const std::string& prompt, int minVal, int maxVal);

// Получить непустую строку
std::string getNonEmptyString(const std::string& prompt);

// Проверка, что строка содержит только цифры
bool isNumericString(const std::string& str);

// Очистка буфера ввода
void clearInputBuffer();

#endif // INPUT_VALIDATION_H
