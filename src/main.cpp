#include "../include/common.h"
#include "../include/menu.h"
#include "../utils/input_validation.h"

using namespace std;

void printMainMenu() {
    cout << "\n========================================\n";
    cout << "   ПРОГРАММА ШИФРОВАНИЯ - ГЛАВНОЕ МЕНЮ\n";
    cout << "========================================\n";
    cout << "1. Шифр Цезаря\n";
    cout << "2. Шифр Плейфера\n";
    cout << "3. Протокол Шамира (обмен ключами)\n";
    cout << "0. Выход\n";
    cout << "----------------------------------------\n";
}

int main() {
    cout << "=========================================\n";
    cout << "  Криптографическое приложение\n";
    cout << "  Цезарь | Плейфер | Шамир\n";
    cout << "=========================================\n";
    
    while (true) {
        try {
            printMainMenu();
            int choice = getValidInt("Ваш выбор: ", 0, 3);
            
            switch (static_cast<CipherChoice>(choice)) {
                case CipherChoice::Caesar:
                    caesarMenu();
                    break;
                    
                case CipherChoice::Playfair:
                    playfairMenu();
                    break;
                    
                case CipherChoice::Shamir:
                    shamirMenu();
                    break;
                    
                case CipherChoice::Exit:
                    cout << "\n========================================\n";
                    cout << "   Спасибо за использование программы!\n";
                    cout << "========================================\n";
                    return 0;
                    
                default:
                    cout << "Неверный выбор!\n";
                    break;
            }
            
        } catch (const exception& e) {
            cerr << "\n[ОШИБКА] " << e.what() << "\n";
            clearInputBuffer();
        }
    }
    
    return 0;
}
