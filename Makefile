# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -fPIC
LDFLAGS = -Wl,-rpath=./build/libs

# Директории
BUILD_DIR = build
LIB_DIR = $(BUILD_DIR)/libs
SRC_DIR = src
CIPHER_DIR = ciphers
UTILS_DIR = utils

# Исходные файлы
UTILS_SRC = $(UTILS_DIR)/input_validation.cpp \
            $(UTILS_DIR)/crypto_math.cpp \
            $(UTILS_DIR)/file_utils.cpp

MENU_SRC = $(SRC_DIR)/main.cpp \
           $(SRC_DIR)/caesar_menu.cpp \
           $(SRC_DIR)/playfair_menu.cpp \
           $(SRC_DIR)/shamir_menu.cpp

# Объектные файлы утилит
UTILS_OBJ = $(BUILD_DIR)/input_validation.o \
            $(BUILD_DIR)/crypto_math.o \
            $(BUILD_DIR)/file_utils.o

# Цели
TARGET = $(BUILD_DIR)/cipher_app
LIBS = $(LIB_DIR)/libcaesar.so \
       $(LIB_DIR)/libplayfair.so \
       $(LIB_DIR)/libshamir.so

.PHONY: all clean libs app dirs test

all: dirs libs app

# Создание директорий
dirs:
	@mkdir -p $(BUILD_DIR) $(LIB_DIR)

# Компиляция библиотек шифров
$(LIB_DIR)/libcaesar.so: $(CIPHER_DIR)/caesar.cpp
	@echo "Компиляция библиотеки Caesar..."
	$(CXX) $(CXXFLAGS) -shared -o $@ $<

$(LIB_DIR)/libplayfair.so: $(CIPHER_DIR)/playfair.cpp
	@echo "Компиляция библиотеки Playfair..."
	$(CXX) $(CXXFLAGS) -shared -o $@ $<

$(LIB_DIR)/libshamir.so: $(CIPHER_DIR)/shamir.cpp $(BUILD_DIR)/crypto_math.o
	@echo "Компиляция библиотеки Shamir..."
	$(CXX) $(CXXFLAGS) -shared -o $@ $^

# Компиляция объектных файлов утилит
$(BUILD_DIR)/input_validation.o: $(UTILS_DIR)/input_validation.cpp
	@echo "Компиляция input_validation..."
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BUILD_DIR)/crypto_math.o: $(UTILS_DIR)/crypto_math.cpp
	@echo "Компиляция crypto_math..."
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BUILD_DIR)/file_utils.o: $(UTILS_DIR)/file_utils.cpp
	@echo "Компиляция file_utils..."
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Компиляция основного приложения
$(TARGET): $(MENU_SRC) $(UTILS_OBJ) $(LIBS)
	@echo "Компиляция основного приложения..."
	$(CXX) $(CXXFLAGS) -o $@ $(MENU_SRC) $(UTILS_OBJ) \
		-L$(LIB_DIR) -lcaesar -lplayfair -lshamir $(LDFLAGS)
	@echo "✓ Компиляция завершена успешно!"

# Упрощённые цели
libs: dirs $(LIBS)

app: $(TARGET)

# Тестовый запуск
test: all
	@echo "\n=== Создание тестовых файлов ==="
	@mkdir -p tests
	@echo "Hello, World! Это тест шифрования." > tests/test_small.txt
	@echo "Привет! Это тест с русским текстом и спецсимволами: @#$%^&*" > tests/test_russian.txt
	@dd if=/dev/urandom of=tests/test_binary.bin bs=1K count=10 2>/dev/null
	@echo "✓ Тестовые файлы созданы в папке tests/"
	@echo "\nЗапуск программы:"
	@$(TARGET)

# Очистка
clean:
	@echo "Очистка..."
	@rm -rf $(BUILD_DIR)
	@rm -f temp_input.txt
	@echo "✓ Очистка завершена"

# Полная очистка (включая тесты)
distclean: clean
	@rm -rf tests
	@echo "✓ Полная очистка завершена"

# Информация
info:
	@echo "=== Информация о проекте ==="
	@echo "Компилятор: $(CXX)"
	@echo "Флаги: $(CXXFLAGS)"
	@echo "Исполняемый файл: $(TARGET)"
	@echo "Библиотеки:"
	@echo "  - $(LIB_DIR)/libcaesar.so"
	@echo "  - $(LIB_DIR)/libplayfair.so"
	@echo "  - $(LIB_DIR)/libshamir.so"
