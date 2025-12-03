#pragma once
#include <vector>
#include <string>
#include <map>

class modAlphaCipher
{
private:
    // Русский алфавит (Верхний регистр)
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

    // Массив для поиска номера символа
    std::map<wchar_t, int> alphaNum;

    // Ключ в виде вектора чисел
    std::vector<int> key;

    // Преобразование строки в вектор чисел
    std::vector<int> convert(const std::wstring& s);

    // Преобразование вектора чисел в строку
    std::wstring convert(const std::vector<int>& v);

public:
    // Конструктор с ключом
    modAlphaCipher(const std::wstring& k);

    // Шифрование и дешифрование
    std::wstring encrypt(const std::wstring& open_text);
    std::wstring decrypt(const std::wstring& cipher_text);
};
