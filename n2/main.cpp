#include <iostream>
#include <string>
#include <limits>
#include "table_cipher.h"

void show_menu() {
    std::cout << "\n=== Шифр табличной маршрутной перестановки ===" << std::endl;
    std::cout << "1. Зашифровать текст" << std::endl;
    std::cout << "2. Расшифровать текст" << std::endl;
    std::cout << "3. Выйти" << std::endl;
    std::cout << "Выберите действие: ";
}

int main() {
    try {
        int key;
        std::cout << "Введите ключ (количество столбцов): ";
        // обработка ввода ключа
        while (!(std::cin >> key) || key <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Неверный ключ. Введите положительное число: ";
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистить остаток строки

        TableCipher cipher(key);

        int choice = 0;
        std::string text;

        do {
            show_menu();
            // ввод меню
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Неверный ввод! Пожалуйста, введите число." << std::endl;
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистить остаток строки

            switch (choice) {
                case 1: {
                    std::cout << "Введите текст для шифрования: ";
                    std::getline(std::cin, text);
                    std::string encrypted = cipher.encrypt(text);
                    std::cout << "Зашифрованный текст: " << encrypted << std::endl;
                    break;
                }
                case 2: {
                    std::cout << "Введите текст для расшифровки: ";
                    std::getline(std::cin, text);
                    std::string decrypted = cipher.decrypt(text);
                    std::cout << "Расшифрованный текст: " << decrypted << std::endl;
                    break;
                }
                case 3:
                    std::cout << "Выход из программы." << std::endl;
                    break;
                default:
                    std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
                    break;
            }
        } while (choice != 3);

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 0;
    }

    return 0;
}