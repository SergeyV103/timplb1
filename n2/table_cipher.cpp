#include "table_cipher.h"
#include <stdexcept>
#include <vector>
#include <string>
#include <codecvt>
#include <locale>
#include <algorithm>

namespace {
    // Преобразование UTF-8 строки в wide-строку
    std::wstring utf8_to_wstring(const std::string& s) {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
        return conv.from_bytes(s);
    }

    // Преобразование wide-строки обратно в UTF-8
    std::string wstring_to_utf8(const std::wstring& w) {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
        return conv.to_bytes(w);
    }

    // Преобразование строки в верхний регистр с поддержкой русского языка
    std::wstring to_upper_utf8_w(const std::wstring& w) {
        std::wstring out = w;
        for (auto& ch : out) {
            // ASCII латиница
            if (ch >= L'a' && ch <= L'z') ch = ch - 32;
            // Русские буквы: нижний регистр -> верхний
            if (ch >= 0x0430 && ch <= 0x044F) ch = ch - 0x20;
            // Ё (ё -> Ё)
            if (ch == 0x0451) ch = 0x0401;
            // Верхний регистр без изменений
        }
        return out;
    }

    // Удаление пробелов и других символов из wide-строки, кроме русских букв
    std::wstring remove_non_russian_w(const std::wstring& w) {
        std::wstring res;
        for (wchar_t ch : w) {
            if ((ch >= 0x0410 && ch <= 0x042F) || // А-Я
                (ch >= 0x0430 && ch <= 0x044F) || // а-я
                (ch == 0x0401) || (ch == 0x0451))   // Ёё
            {
                res += ch;
            }
        }
        return res;
    }


    std::wstring process_to_upper_no_non_russian(const std::string& text) {
        std::wstring w = utf8_to_wstring(text);
        w = to_upper_utf8_w(w);
        w = remove_non_russian_w(w);
        return w;
    }
}

TableCipher::TableCipher(int k) {
    if (k <= 0) {
        throw std::invalid_argument("Ключ должен быть положительным числом");
    }
    key = k;
}

std::string TableCipher::encrypt(const std::string& text) {
    // Преобразование текста в верхний регистр и удаление не-русских символов
    std::wstring processed = process_to_upper_no_non_russian(text);
    if (processed.empty()) return "";

    // Счёт количества строк
    int rows = (int(processed.size()) + key - 1) / key;

    // Таблица типа wchar_t
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));

    // Запись по горизонтали слева направо, сверху вниз
    size_t index = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < key; j++) {
            if (index < processed.size()) {
                table[i][j] = processed[index++];
            }
        }
    }

    // Считывание сверху вниз, справа налево
    std::wstring result;
    for (int j = key - 1; j >= 0; --j) {
        for (int i = 0; i < rows; ++i) {
            if (table[i][j] != L' ') {
                result += table[i][j];
            }
        }
    }

    return wstring_to_utf8(result);
}

std::string TableCipher::decrypt(const std::string& cipher_text) {
    // Преобразование текста в верхний регистр и удаление не-русских символов
    std::wstring processed = process_to_upper_no_non_russian(cipher_text);
    if (processed.empty()) return "";

    // Вычисляем количество строк (как и в encrypt)
    int rows = (int(processed.size()) + key - 1) / key;

    // Создаем пустую таблицу
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));

    // Заполняем таблицу при считывании сверху вниз, справа налево
    size_t index = 0;
    for (int j = key - 1; j >= 0; --j) {
        for (int i = 0; i < rows; ++i) {
            if (index < processed.size()) {
                table[i][j] = processed[index++];
            }
        }
    }

    // Чтение по горизонтали слева направо, сверху вниз
    std::wstring result;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < key; ++j) {
            if (table[i][j] != L' ') {
                result += table[i][j];
            }
        }
    }

    return wstring_to_utf8(result);
}
