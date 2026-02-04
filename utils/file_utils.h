#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include "../include/common.h"

// Проверка существования файла
bool fileExists(const std::string& path);

// Получение размера файла
uint64_t getFileSize(const std::string& path);

// Валидация входных данных
void validateInput(const std::string& text, const std::string& key, 
                   const std::string& filename, const std::string& password);

// Чтение всего файла в строку (для маленьких файлов/консоли)
std::string readFileToString(const std::string& path);

// Потоковое шифрование файла
void encryptFileStreaming(
    const std::string& inputPath,
    const std::string& outputPath,
    void (*encryptFunc)(const uint8_t*, uint8_t*, size_t, const std::string&),
    const std::string& key,
    const std::string& password,
    size_t blockSize
);

// Потоковое дешифрование файла
void decryptFileStreaming(
    const std::string& inputPath,
    const std::string& outputPath,
    void (*decryptFunc)(const uint8_t*, uint8_t*, size_t, const std::string&),
    const std::string& key,
    const std::string& password,
    size_t blockSize
);

#endif // FILE_UTILS_H
