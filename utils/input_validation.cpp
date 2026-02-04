#include "input_validation.h"

using namespace std;

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getValidInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        
        if (cin.fail()) {
            clearInputBuffer();
            cerr << "Ошибка: введите число от " << minVal << " до " << maxVal << "\n";
            continue;
        }
        
        if (value < minVal || value > maxVal) {
            cerr << "Ошибка: число должно быть от " << minVal << " до " << maxVal << "\n";
            clearInputBuffer();
            continue;
        }
        
        clearInputBuffer();
        return value;
    }
}

string getNonEmptyString(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        
        if (input.empty()) {
            cerr << "Ошибка: строка не может быть пустой\n";
            continue;
        }
        
        return input;
    }
}

bool isNumericString(const string& str) {
    if (str.empty()) return false;
    
    for (char c : str) {
        if (!isdigit(c)) return false;
    }
    return true;
}
