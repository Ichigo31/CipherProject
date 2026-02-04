#ifndef CRYPTO_MATH_H
#define CRYPTO_MATH_H

#include "../include/common.h"

// Проверка, является ли число простым
bool isPrime(int64_t n);

// Быстрое возведение в степень по модулю: (base^exponent) % mod
int64_t modExp(int64_t base, int64_t exponent, int64_t mod);

// Нахождение обратного элемента по модулю: a^(-1) mod m
int64_t modInverse(int64_t a, int64_t m);

// Генерация случайного числа в диапазоне [min, max]
int64_t randomInRange(int64_t min, int64_t max);

#endif // CRYPTO_MATH_H
