#ifndef MENU_H
#define MENU_H

#include "common.h"

// Перечисления для меню
enum class CipherChoice {
    Caesar = 1,
    Playfair = 2,
    Shamir = 3,
    Exit = 0
};

enum class OperationType {
    Encrypt = 1,
    Decrypt = 2,
    GenerateKey = 3,
    Back = 0
};

enum class DataSource {
    Console = 1,
    File = 2,
    Back = 0
};

// Функции меню для каждого шифра
void caesarMenu();
void playfairMenu();
void shamirMenu();

#endif // MENU_H
