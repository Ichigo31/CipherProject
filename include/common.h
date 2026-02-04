#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdint>
#include <stdexcept>
#include <limits>

// Общие константы
const size_t CHUNK_SIZE = 65536; // 64 KB для потоковой обработки

// Макросы экспорта для библиотек
#ifdef _WIN32
    #define CIPHER_API extern "C" __declspec(dllexport)
#else
    #define CIPHER_API extern "C"
#endif

#endif // COMMON_H
