#include "file_utils.h"
#include <sys/stat.h>

using namespace std;

bool fileExists(const string& path) {
    ifstream file(path);
    return file.good();
}

uint64_t getFileSize(const string& path) {
    struct stat stat_buf;
    int rc = stat(path.c_str(), &stat_buf);
    return rc == 0 ? stat_buf.st_size : 0;
}

void validateInput(const string& text, const string& key, 
                   const string& filename, const string& password) {
    if (text.empty()) {
        throw runtime_error("Ошибка: текст не может быть пустым");
    }
    if (key.empty()) {
        throw runtime_error("Ошибка: ключ не может быть пустым");
    }
    if (filename.empty()) {
        throw runtime_error("Ошибка: имя файла не может быть пустым");
    }
    if (password.empty()) {
        throw runtime_error("Ошибка: пароль не может быть пустым");
    }
}

string readFileToString(const string& path) {
    ifstream file(path, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Ошибка: невозможно открыть файл " + path);
    }
    
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    return content;
}

void encryptFileStreaming(
    const string& inputPath,
    const string& outputPath,
    void (*encryptFunc)(const uint8_t*, uint8_t*, size_t, const string&),
    const string& key,
    const string& password,
    size_t blockSize
) {
    ifstream inFile(inputPath, ios::binary);
    if (!inFile.is_open()) {
        throw runtime_error("Ошибка: невозможно открыть файл " + inputPath);
    }
    
    ofstream outFile(outputPath, ios::binary);
    if (!outFile.is_open()) {
        inFile.close();
        throw runtime_error("Ошибка: невозможно создать файл " + outputPath);
    }
    
    try {
        // 1. Записываем длину пароля (1 байт)
        if (password.length() > 255) {
            throw runtime_error("Ошибка: пароль слишком длинный (макс. 255 символов)");
        }
        uint8_t pswdLen = static_cast<uint8_t>(password.length());
        outFile.put(pswdLen);
        
        // 2. Шифруем и записываем пароль С PADDING до blockSize
        size_t pswdWithPadding = password.length();
        if (pswdWithPadding % blockSize != 0) {
            pswdWithPadding += blockSize - (pswdWithPadding % blockSize);
        }
        
        vector<uint8_t> pswdBuffer(pswdWithPadding, 0);
        for (size_t i = 0; i < password.length(); i++) {
            pswdBuffer[i] = static_cast<uint8_t>(password[i]);
        }
        
        vector<uint8_t> pswdEncrypted(pswdWithPadding);
        encryptFunc(pswdBuffer.data(), pswdEncrypted.data(), pswdWithPadding, key);
        outFile.write(reinterpret_cast<char*>(pswdEncrypted.data()), pswdWithPadding);
        
        // 3. Получаем и записываем оригинальный размер файла
        uint64_t originalSize = getFileSize(inputPath);
        outFile.write(reinterpret_cast<char*>(&originalSize), sizeof(uint64_t));
        
        // 4. Потоковое шифрование данных
        const size_t chunkSize = (CHUNK_SIZE / blockSize) * blockSize;
        vector<uint8_t> inBuffer(chunkSize);
        vector<uint8_t> outBuffer(chunkSize);
        
        while (true) {
            inFile.read(reinterpret_cast<char*>(inBuffer.data()), chunkSize);
            size_t bytesRead = inFile.gcount();
            if (bytesRead == 0) break;
            
            // Добавляем padding для последнего блока
            if (inFile.eof() && bytesRead % blockSize != 0) {
                size_t padding = blockSize - (bytesRead % blockSize);
                for (size_t i = 0; i < padding; i++) {
                    inBuffer[bytesRead++] = 0;
                }
            }
            
            // Шифруем чанк
            encryptFunc(inBuffer.data(), outBuffer.data(), bytesRead, key);
            outFile.write(reinterpret_cast<char*>(outBuffer.data()), bytesRead);
        }
        
        inFile.close();
        outFile.close();
        
    } catch (const exception& e) {
        inFile.close();
        outFile.close();
        throw;
    }
}

void decryptFileStreaming(
    const string& inputPath,
    const string& outputPath,
    void (*decryptFunc)(const uint8_t*, uint8_t*, size_t, const string&),
    const string& key,
    const string& password,
    size_t blockSize
) {
    ifstream inFile(inputPath, ios::binary);
    if (!inFile.is_open()) {
        throw runtime_error("Ошибка: невозможно открыть файл " + inputPath);
    }
    
    ofstream outFile(outputPath, ios::binary);
    if (!outFile.is_open()) {
        inFile.close();
        throw runtime_error("Ошибка: невозможно создать файл " + outputPath);
    }
    
    try {
        // 1. Читаем длину пароля
        uint8_t pswdLen = inFile.get();
        
        // 2. Вычисляем размер пароля с padding
        size_t pswdWithPadding = pswdLen;
        if (pswdWithPadding % blockSize != 0) {
            pswdWithPadding += blockSize - (pswdWithPadding % blockSize);
        }
        
        // 3. Читаем и дешифруем пароль с padding
        vector<uint8_t> pswdEncrypted(pswdWithPadding);
        inFile.read(reinterpret_cast<char*>(pswdEncrypted.data()), pswdWithPadding);
        
        vector<uint8_t> pswdDecrypted(pswdWithPadding);
        decryptFunc(pswdEncrypted.data(), pswdDecrypted.data(), pswdWithPadding, key);
        
        // Обрезаем padding до оригинальной длины пароля
        string decryptedPassword(reinterpret_cast<char*>(pswdDecrypted.data()), pswdLen);
        
        // 4. Проверяем пароль
        if (decryptedPassword != password) {
            throw runtime_error("Ошибка: неверный пароль!");
        }
        
        // 5. Читаем оригинальный размер файла
        uint64_t originalSize;
        inFile.read(reinterpret_cast<char*>(&originalSize), sizeof(uint64_t));
        
        // 6. Потоковое дешифрование данных
        const size_t chunkSize = (CHUNK_SIZE / blockSize) * blockSize;
        vector<uint8_t> inBuffer(chunkSize);
        vector<uint8_t> outBuffer(chunkSize);
        uint64_t totalWritten = 0;
        
        while (true) {
            inFile.read(reinterpret_cast<char*>(inBuffer.data()), chunkSize);
            size_t bytesRead = inFile.gcount();
            if (bytesRead == 0) break;
            
            // Дешифруем чанк
            decryptFunc(inBuffer.data(), outBuffer.data(), bytesRead, key);
            
            // Определяем сколько байт записать (учитываем оригинальный размер)
            size_t bytesToWrite = bytesRead;
            if (totalWritten + bytesRead > originalSize) {
                bytesToWrite = originalSize - totalWritten;
            }
            
            outFile.write(reinterpret_cast<char*>(outBuffer.data()), bytesToWrite);
            totalWritten += bytesToWrite;
            
            if (totalWritten >= originalSize) break;
        }
        
        inFile.close();
        outFile.close();
        
    } catch (const exception& e) {
        inFile.close();
        outFile.close();
        throw;
    }
}
