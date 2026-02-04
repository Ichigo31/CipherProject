#include "crypto_math.h"
#include <random>

using namespace std;

bool isPrime(int64_t n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    for (int64_t i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

int64_t modExp(int64_t base, int64_t exponent, int64_t mod) {
    int64_t result = 1;
    base = base % mod;
    
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % mod;
        }
        exponent = exponent >> 1;
        base = (base * base) % mod;
    }
    
    return result;
}

int64_t modInverse(int64_t a, int64_t m) {
    a = a % m;
    for (int64_t x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    throw runtime_error("Обратного элемента не существует");
}

int64_t randomInRange(int64_t min, int64_t max) {
    random_device rd;
    mt19937_64 gen(rd());
    uniform_int_distribution<int64_t> dis(min, max);
    return dis(gen);
}
