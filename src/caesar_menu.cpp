#include "../include/menu.h"
#include "../include/common.h"
#include "../ciphers/caesar.h"
#include "../utils/input_validation.h"
#include "../utils/file_utils.h"

using namespace std;

void printCaesarMenu() {
    cout << "\n========================================\n";
    cout << "          ШИФР ЦЕЗАРЯ - МЕНЮ\n";
    cout << "========================================\n";
    cout << "1. Зашифровать\n";
    cout << "2. Расшифровать\n";
    cout << "3. Сгенерировать ключ\n";
    cout << "0. Назад\n";
    cout << "----------------------------------------\n";
}

void caesarEncryptProcess() {
    cout << "\n--- Шифрование шифром Цезаря ---\n";
    
    // Выбор источника данных
    cout << "\nИсточник данных:\n";
    cout << "1. Ввести текст в консоли\n";
    cout << "2. Выбрать файл\n";
    cout << "0. Назад\n";
    
    int source = getValidInt("Ваш выбор: ", 0, 2);
    if (source == 0) return;
    
    // Получаем ключ
    string key;
    while (true) {
        key = getNonEmptyString("Введите ключ (число 0-255): ");
        if (caesarValidateKey(key)) {
            break;
        }
        cout << "[ОШИБКА] Ключ должен быть числом от 0 до 255\n";
    }
    
    // Получаем пароль
    string password = getNonEmptyString("Придумайте пароль для защиты: ");
    
    if (source == 1) {
        // Консольный ввод
        string text = getNonEmptyString("Введите текст для шифрования: ");
        string outputFile = getNonEmptyString("Имя файла для сохранения: ");
        
        // Создаём временный файл для текста
        ofstream tempFile("temp_input.txt");
        tempFile << text;
        tempFile.close();
        
        // Шифруем
        encryptFileStreaming("temp_input.txt", outputFile, caesarEncrypt, key, password, 1);
        
        // Удаляем временный файл
        remove("temp_input.txt");
        
        cout << "[OK] Текст успешно зашифрован! Файл: " << outputFile << "\n";
        
    } else {
        // Файловый ввод
        string inputFile = getNonEmptyString("Путь к исходному файлу: ");
        
        if (!fileExists(inputFile)) {
            throw runtime_error("Файл не существует: " + inputFile);
        }
        
        string outputFile = getNonEmptyString("Имя файла для сохранения: ");
        
        // Шифруем
        encryptFileStreaming(inputFile, outputFile, caesarEncrypt, key, password, 1);
        
        cout << "[OK] Файл успешно зашифрован! Файл: " << outputFile << "\n";
    }
}

void caesarDecryptProcess() {
    cout << "\n--- Дешифрование шифра Цезаря ---\n";
    
    string inputFile = getNonEmptyString("Путь к зашифрованному файлу: ");
    
    if (!fileExists(inputFile)) {
        throw runtime_error("Файл не существует: " + inputFile);
    }
    
    string outputFile = getNonEmptyString("Имя файла для расшифрованных данных: ");
    
    // Получаем ключ
    string key;
    while (true) {
        key = getNonEmptyString("Введите ключ (число 0-255): ");
        if (caesarValidateKey(key)) {
            break;
        }
        cout << "[ОШИБКА] Ключ должен быть числом от 0 до 255\n";
    }
    
    string password = getNonEmptyString("Введите пароль: ");
    
    // Дешифруем
    decryptFileStreaming(inputFile, outputFile, caesarDecrypt, key, password, 1);
    
    cout << "[OK] Файл успешно расшифрован! Файл: " << outputFile << "\n";
}

void caesarGenerateKeyProcess() {
    cout << "\n--- Генератор ключей для шифра Цезаря ---\n";
    
    string key = caesarGenerateKey();
    cout << "\n========================================\n";
    cout << "   Сгенерированный ключ: " << key << "\n";
    cout << "========================================\n";
    
    cout << "\n1. Использовать этот ключ для шифрования\n";
    cout << "2. Сгенерировать новый ключ\n";
    cout << "3. Сохранить ключ в файл\n";
    cout << "0. Назад\n";
    
    int choice = getValidInt("Ваш выбор: ", 0, 3);
    
    if (choice == 1) {
        cout << "\nКлюч: " << key << " (запомните его!)\n";
        caesarEncryptProcess();
    } else if (choice == 2) {
        caesarGenerateKeyProcess();
    } else if (choice == 3) {
        string filename = getNonEmptyString("Имя файла для сохранения ключа: ");
        ofstream file(filename);
        file << "=== Ключ для шифра Цезаря ===\n";
        file << "Ключ: " << key << "\n";
        file.close();
        cout << "[OK] Ключ сохранен в файл: " << filename << "\n";
    }
}

void caesarMenu() {
    while (true) {
        try {
            printCaesarMenu();
            int choice = getValidInt("Ваш выбор: ", 0, 3);
            
            switch (static_cast<OperationType>(choice)) {
                case OperationType::Encrypt:
                    caesarEncryptProcess();
                    break;
                    
                case OperationType::Decrypt:
                    caesarDecryptProcess();
                    break;
                    
                case OperationType::GenerateKey:
                    caesarGenerateKeyProcess();
                    break;
                    
                case OperationType::Back:
                    return;
                    
                default:
                    cout << "Неверный выбор!\n";
                    break;
            }
            
        } catch (const exception& e) {
            cerr << "\n[ОШИБКА] " << e.what() << "\n";
        }
    }
}
