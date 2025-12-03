#include <iostream>
#include <locale>
#include <algorithm>
#include "modAlphaCipher.h"

using namespace std;

// Функция для очистки текста от пробелов и других символов
wstring cleanText(const wstring& text) {
    wstring result;
    for (wchar_t c : text) {
        if ((c >= L'А' && c <= L'Я') || c == L'Ё') {
            result += c;
        }
    }
    return result;
}

void check(const wstring& Text, const wstring& key)
{
    wstring cipherText;
    wstring decryptedText;
    modAlphaCipher cipher(key);

    // Очистка текста перед шифрованием
    wstring cleanInput = cleanText(Text);

    cipherText = cipher.encrypt(cleanInput);
    decryptedText = cipher.decrypt(cipherText);

    wcout << L"key=" << key << endl;
    wcout << L"Text=" << Text << endl;
    wcout << L"cipherText=" << cipherText << endl;
    wcout << L"decryptedText=" << decryptedText << endl;

    if (cleanInput == decryptedText)
        wcout << L"Ok\n";
    else
        wcout << L"Err\n";
}

int main()
{
    // Локаль для поддержки русского языка
    locale::global(locale("ru_RU.UTF-8"));
    wcin.imbue(locale("ru_RU.UTF-8"));
    wcout.imbue(locale("ru_RU.UTF-8"));

    // Примеры для тестирования в вводе
    check(L"ВЕЧЕРНЯЯ ЗАРЯ", L"КЛЮЧ");
    check(L"МОЁ6ПОЛЕ", L"КЛЮЧ");
    check(L"ТЕКСТ ABCD", L"КЛЮЧ");
    return 0;
}
