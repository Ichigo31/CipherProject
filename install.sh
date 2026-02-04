#!/bin/bash

echo "========================================"
echo "   УСТАНОВКА CIPHER APPLICATION v1.0"
echo "========================================"

# Проверка компилятора
echo ""
echo "[1/5] Проверка компилятора..."
if ! command -v g++ &> /dev/null; then
    echo "[ОШИБКА] g++ не найден"
    echo "Установите g++:"
    echo "  Ubuntu/Debian: sudo apt install g++"
    echo "  Fedora: sudo dnf install gcc-c++"
    echo "  Arch: sudo pacman -S gcc"
    exit 1
fi
echo "[OK] g++ найден: $(g++ --version | head -n1)"

# Проверка make
if ! command -v make &> /dev/null; then
    echo "[ОШИБКА] make не найден"
    echo "Установите make:"
    echo "  Ubuntu/Debian: sudo apt install make"
    exit 1
fi
echo "[OK] make найден"

# Создание директорий
echo ""
echo "[2/5] Создание структуры папок..."
mkdir -p build/libs tests
echo "[OK] Директории созданы"

# Компиляция
echo ""
echo "[3/5] Компиляция проекта..."
if make all; then
    echo "[OK] Компиляция успешна"
else
    echo "[ОШИБКА] Ошибка компиляции"
    exit 1
fi

# Создание тестовых файлов
echo ""
echo "[4/5] Создание тестовых файлов..."
echo "Hello, World! Это тестовый файл для шифрования." > tests/test_small.txt
echo "Привет! Это тест с русским текстом, английским и спецсимволами: @#$%^&*()" > tests/test_russian.txt
dd if=/dev/urandom of=tests/test_binary.bin bs=1K count=10 2>/dev/null
dd if=/dev/urandom of=tests/test_large.bin bs=1M count=1 2>/dev/null
echo "[OK] Тестовые файлы созданы"

# Создание ярлыка на рабочем столе (опционально)
DESKTOP_FILE_CREATED=""
echo ""
echo "[5/5] Создание ярлыка..."

# Пытаемся получить путь рабочего стола корректно (XDG)
DESKTOP_DIR="$(xdg-user-dir DESKTOP 2>/dev/null)"

# Fallback, если xdg-user-dir недоступен или вернул пусто
if [ -z "$DESKTOP_DIR" ] || [ ! -d "$DESKTOP_DIR" ]; then
    if [ -d "$HOME/Desktop" ]; then
        DESKTOP_DIR="$HOME/Desktop"
    elif [ -d "$HOME/Рабочий стол" ]; then
        DESKTOP_DIR="$HOME/Рабочий стол"
    fi
fi
PROJECT_DIR="$(pwd)"
DESKTOP_DIR="$(xdg-user-dir DESKTOP 2>/dev/null)"

if [ -z "$DESKTOP_DIR" ] || [ ! -d "$DESKTOP_DIR" ]; then
  [ -d "$HOME/Desktop" ] && DESKTOP_DIR="$HOME/Desktop"
  [ -d "$HOME/Рабочий стол" ] && DESKTOP_DIR="$HOME/Рабочий стол"
fi

if [ -n "$DESKTOP_DIR" ] && [ -d "$DESKTOP_DIR" ]; then
  DESKTOP_FILE="$DESKTOP_DIR/CipherApp.desktop"

  cat > "$DESKTOP_FILE" << EOF
[Desktop Entry]
Type=Application
Name=Cipher Application
Comment=Криптографическое приложение (Caesar, Playfair, Shamir)
Terminal=true
Categories=Utility;Security;
Icon=utilities-terminal
Exec=bash -lc 'cd "$PROJECT_DIR" && ./build/cipher_app'
Path=$PROJECT_DIR
EOF

  chmod +x "$DESKTOP_FILE"
  echo "[OK] Ярлык создан: $DESKTOP_FILE"
  DESKTOP_FILE_CREATED="$DESKTOP_FILE"
else
  echo "[INFO] Рабочий стол не найден, ярлык не создан"
fi



# Завершение
echo ""
echo "========================================"
echo "      УСТАНОВКА ЗАВЕРШЕНА УСПЕШНО"
echo "========================================"
echo ""
echo "Запуск программы:"
echo "  ./build/cipher_app"
if [ -n "$DESKTOP_FILE_CREATED" ]; then
  echo "  или с ярлыка на рабочем столе: $DESKTOP_FILE_CREATED"
fi
echo "Тестовые файлы находятся в папке: tests/"
echo "Для удаления программы запустите: ./uninstall.sh"
