#!/bin/bash

echo "========================================"
echo "   УДАЛЕНИЕ CIPHER APPLICATION v1.0"
echo "========================================"
echo ""
echo "ВНИМАНИЕ: Это действие удалит все скомпилированные файлы."
echo -n "Продолжить? (y/n): "
read -r response

if [[ ! "$response" =~ ^[Yy]$ ]]; then
    echo ""
    echo "Удаление отменено"
    exit 0
fi

# Удаление скомпилированных файлов
echo ""
echo "[1/4] Удаление скомпилированных файлов..."
if make clean 2>/dev/null; then
    echo "[OK] Скомпилированные файлы удалены"
else
    rm -rf build
    echo "[OK] Папка build удалена"
fi

# Удаление временных файлов
echo ""
echo "[2/4] Удаление временных файлов..."
rm -f temp_input.txt
echo "[OK] Временные файлы удалены"

# Удаление тестовых файлов (опционально)
echo ""
echo -n "[3/4] Удалить тестовые файлы в папке tests/? (y/n): "
read -r response
if [[ "$response" =~ ^[Yy]$ ]]; then
    rm -rf tests
    echo "[OK] Тестовые файлы удалены"
else
    echo "[INFO] Тестовые файлы сохранены"
fi

# Удаление ярлыка
echo ""
echo "[4/4] Удаление ярлыка..."

DESKTOP_DIR="$(xdg-user-dir DESKTOP 2>/dev/null)"

if [ -z "$DESKTOP_DIR" ] || [ ! -d "$DESKTOP_DIR" ]; then
    if [ -d "$HOME/Desktop" ]; then
        DESKTOP_DIR="$HOME/Desktop"
    elif [ -d "$HOME/Рабочий стол" ]; then
        DESKTOP_DIR="$HOME/Рабочий стол"
    fi
fi

if [ -n "$DESKTOP_DIR" ] && [ -d "$DESKTOP_DIR" ]; then
    DESKTOP_FILE="$DESKTOP_DIR/CipherApp.desktop"
    if [ -f "$DESKTOP_FILE" ]; then
        rm "$DESKTOP_FILE"
        echo "[OK] Ярлык удален: $DESKTOP_FILE"
    else
        echo "[INFO] Ярлык не найден: $DESKTOP_FILE"
    fi
else
    echo "[INFO] Рабочий стол не найден, ярлык не удален"
fi


# Завершение
echo ""
echo "========================================"
echo "       УДАЛЕНИЕ ЗАВЕРШЕНО УСПЕШНО"
echo "========================================"
echo ""
echo "Исходные коды остались на месте."
echo "Для повторной установки запустите: ./install.sh"
