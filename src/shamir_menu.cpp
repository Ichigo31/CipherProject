#include "../include/menu.h"
#include "../include/common.h"
#include "../ciphers/shamir.h"
#include "../ciphers/caesar.h"
#include "../ciphers/playfair.h"
#include "../utils/input_validation.h"
#include "../utils/file_utils.h"

using namespace std;

void printShamirMenu() {
    cout << "\n========================================\n";
    cout << "    ПРОТОКОЛ ШАМИРА (ОБМЕН КЛЮЧАМИ)\n";
    cout << "========================================\n";
    cout << "1. Начать интерактивный обмен ключами\n";
    cout << "0. Назад\n";
    cout << "----------------------------------------\n";
}

void useShamirKeyForEncryption(const string& shamirKey) {
    cout << "\n========================================\n";
    cout << "   Общий ключ получен: " << shamirKey << "\n";
    cout << "========================================\n";
    
    cout << "\nХотите использовать его для шифрования?\n";
    cout << "1. Шифр Цезаря (ключ = " << (stoll(shamirKey) % 256) << ")\n";
    cout << "2. Шифр Плейфера (ключ = \"" << shamirKey << "\")\n";
    cout << "3. Сохранить ключ в файл\n";
    cout << "0. Назад\n";
    
    int choice = getValidInt("Ваш выбор: ", 0, 3);
    
    if (choice == 1) {
        // Цезарь
        cout << "\n--- Шифрование шифром Цезаря с ключом Шамира ---\n";
        
        string caesarKey = to_string(stoll(shamirKey) % 256);
        cout << "Используется ключ: " << caesarKey << "\n";
        
        // Выбор источника данных
        cout << "\nИсточник данных:\n";
        cout << "1. Ввести текст в консоли\n";
        cout << "2. Выбрать файл\n";
        cout << "0. Назад\n";
        
        int source = getValidInt("Ваш выбор: ", 0, 2);
        if (source == 0) return;
        
        string password = getNonEmptyString("Придумайте пароль для защиты: ");
        
        if (source == 1) {
            string text = getNonEmptyString("Введите текст для шифрования: ");
            string outputFile = getNonEmptyString("Имя файла для сохранения: ");
            
            ofstream tempFile("temp_input.txt");
            tempFile << text;
            tempFile.close();
            
            encryptFileStreaming("temp_input.txt", outputFile, caesarEncrypt, caesarKey, password, 1);
            remove("temp_input.txt");
            
            cout << "[OK] Текст успешно зашифрован! Файл: " << outputFile << "\n";
        } else {
            string inputFile = getNonEmptyString("Путь к исходному файлу: ");
            if (!fileExists(inputFile)) {
                throw runtime_error("Файл не существует: " + inputFile);
            }
            string outputFile = getNonEmptyString("Имя файла для сохранения: ");
            
            encryptFileStreaming(inputFile, outputFile, caesarEncrypt, caesarKey, password, 1);
            
            cout << "[OK] Файл успешно зашифрован! Файл: " << outputFile << "\n";
        }
        
    } else if (choice == 2) {
        // Плейфер
        cout << "\n--- Шифрование шифром Плейфера с ключом Шамира ---\n";
        cout << "Используется ключ: \"" << shamirKey << "\"\n";
        
        // Выбор источника данных
        cout << "\nИсточник данных:\n";
        cout << "1. Ввести текст в консоли\n";
        cout << "2. Выбрать файл\n";
        cout << "0. Назад\n";
        
        int source = getValidInt("Ваш выбор: ", 0, 2);
        if (source == 0) return;
        
        string password = getNonEmptyString("Придумайте пароль для защиты: ");
        
        if (source == 1) {
            string text = getNonEmptyString("Введите текст для шифрования: ");
            string outputFile = getNonEmptyString("Имя файла для сохранения: ");
            
            ofstream tempFile("temp_input.txt");
            tempFile << text;
            tempFile.close();
            
            encryptFileStreaming("temp_input.txt", outputFile, playfairEncrypt, shamirKey, password, 2);
            remove("temp_input.txt");
            
            cout << "[OK] Текст успешно зашифрован! Файл: " << outputFile << "\n";
        } else {
            string inputFile = getNonEmptyString("Путь к исходному файлу: ");
            if (!fileExists(inputFile)) {
                throw runtime_error("Файл не существует: " + inputFile);
            }
            string outputFile = getNonEmptyString("Имя файла для сохранения: ");
            
            encryptFileStreaming(inputFile, outputFile, playfairEncrypt, shamirKey, password, 2);
            
            cout << "[OK] Файл успешно зашифрован! Файл: " << outputFile << "\n";
        }
        
    } else if (choice == 3) {
        // Сохранить ключ
        string filename = getNonEmptyString("Имя файла для сохранения ключа: ");
        shamirSaveKeyToFile(shamirKey, filename);
    }
}

void shamirMenu() {
    while (true) {
        try {
            printShamirMenu();
            int choice = getValidInt("Ваш выбор: ", 0, 1);
            
            if (choice == 1) {
                string key = shamirInteractiveExchange();
                
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
                
                useShamirKeyForEncryption(key);
                
            } else if (choice == 0) {
                return;
            }
            
        } catch (const exception& e) {
            cerr << "\n[ОШИБКА] " << e.what() << "\n";
        }
    }
}
