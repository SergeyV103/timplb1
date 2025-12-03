#ifndef TABLE_CIPHER_H
#define TABLE_CIPHER_H

#include <string>
#include <vector>

class TableCipher {
private:
    int key; // количество столбцов
    
public:
    TableCipher(int k); // конструктор с установкой ключа
    std::string encrypt(const std::string& text);
    std::string decrypt(const std::string& cipher_text);
};

#endif