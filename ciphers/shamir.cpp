#include "shamir.h"
#include "../utils/crypto_math.h"
#include "../utils/input_validation.h"

using namespace std;

ShamirKeys shamirGenerateKeys(int64_t p) {
    ShamirKeys keys;
    keys.p = p;
    
    // Генерируем случайное нечётное простое число cA
    keys.c = randomInRange(2, p - 2);
    if (keys.c % 2 == 0) keys.c -= 1;
    
    // Находим простое число
    while (!isPrime(keys.c)) {
        keys.c -= 2;
        if (keys.c < 3) keys.c = 3;
    }
    
    // Находим обратный элемент dA = cA^(-1) mod (p-1)
    keys.d = modInverse(keys.c, p - 1);
    
    return keys;
}

string shamirInteractiveExchange() {
    cout << "\n=== Протокол Шамира (обмен ключами) ===\n";
    
    // Выбор простого числа p
    int64_t p = 1000000007; // По умолчанию
    
    cout << "Простое число p (по умолчанию " << p << "): ";
    string pInput;
    getline(cin, pInput);
    
    if (!pInput.empty()) {
        try {
            int64_t newP = stoll(pInput);
            if (isPrime(newP)) {
                p = newP;
                cout << "Используется p = " << p << "\n";
            } else {
                cout << "Число не простое. Используется p = " << p << "\n";
            }
        } catch (...) {
            cout << "Ошибка ввода. Используется p = " << p << "\n";
        }
    }
    
    // Выбор роли
    cout << "\nВыберите роль:\n";
    cout << "1. Инициатор обмена (Абонент A)\n";
    cout << "2. Ответчик (Абонент B)\n";
    
    int role = getValidInt("Ваш выбор: ", 1, 2);
    
    if (role == 1) {
        // Абонент A
        cout << "\n=== ВЫ - АБОНЕНТ A (Инициатор) ===\n";
        
        auto keys = shamirGenerateKeys(p);
        
        cout << "\nВаши ключи:\n";
        cout << "  Закрытый ключ cA: " << keys.c << "\n";
        cout << "  Обратный ключ dA: " << keys.d << "\n";
        
        // Генерируем сообщение M
        int64_t M = randomInRange(2, p - 2);
        cout << "\nВаше секретное сообщение M: " << M << "\n";
        
        // Шаг 1: вычисляем x1 = M^cA mod p
        int64_t x1 = modExp(M, keys.c, p);
        cout << "\n[ШАГ 1] Отправьте абоненту B значение x1: " << x1 << "\n";
        
        // Шаг 2: получаем x2 от абонента B
        cout << "\n[ШАГ 2] Введите полученное от абонента B значение x2: ";
        string x2Str;
        getline(cin, x2Str);
        int64_t x2 = stoll(x2Str);
        
        // Шаг 3: вычисляем x3 = x2^dA mod p
        int64_t x3 = modExp(x2, keys.d, p);
        cout << "\n[ШАГ 3] Отправьте абоненту B значение x3: " << x3 << "\n";
        
        cout << "\n=== Обмен завершён! ===\n";
        cout << "Общий секретный ключ: " << M << "\n";
        
        return to_string(M);
        
    } else {
        // Абонент B
        cout << "\n=== ВЫ - АБОНЕНТ B (Ответчик) ===\n";
        
        auto keys = shamirGenerateKeys(p);
        
        cout << "\nВаши ключи:\n";
        cout << "  Закрытый ключ cB: " << keys.c << "\n";
        cout << "  Обратный ключ dB: " << keys.d << "\n";
        
        // Шаг 1: получаем x1 от абонента A
        cout << "\n[ШАГ 1] Введите полученное от абонента A значение x1: ";
        string x1Str;
        getline(cin, x1Str);
        int64_t x1 = stoll(x1Str);
        
        // Шаг 2: вычисляем x2 = x1^cB mod p
        int64_t x2 = modExp(x1, keys.c, p);
        cout << "\n[ШАГ 2] Отправьте абоненту A значение x2: " << x2 << "\n";
        
        // Шаг 3: получаем x3 от абонента A
        cout << "\n[ШАГ 3] Введите полученное от абонента A значение x3: ";
        string x3Str;
        getline(cin, x3Str);
        int64_t x3 = stoll(x3Str);
        
        // Восстанавливаем M = x3^dB mod p
        int64_t M = modExp(x3, keys.d, p);
        
        cout << "\n=== Обмен завершён! ===\n";
        cout << "Общий секретный ключ: " << M << "\n";
        
        return to_string(M);
    }
}

void shamirSaveKeyToFile(const string& key, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Ошибка: невозможно создать файл " + filename);
    }
    
    file << "=== Ключ, полученный по протоколу Шамира ===\n";
    file << "Ключ: " << key << "\n";
    file << "\nИспользование:\n";
    file << "  - Шифр Цезаря: " << (stoll(key) % 256) << "\n";
    file << "  - Шифр Плейфера: \"" << key << "\"\n";
    
    file.close();
    cout << "Ключ сохранён в файл: " << filename << "\n";
}
