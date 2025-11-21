#pragma once
#include <string>
#include <vector>
#include <stdexcept> // <- Нужно для std::invalid_argument

// Новый класс исключения
class cipher_error : public std::invalid_argument {
public:
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

class RouteCipher {
private:
    int key; // количество столбцов

public:
    RouteCipher() = delete;
    RouteCipher(int k);
    std::string encrypt(const std::string& text);
    std::string decrypt(const std::string& text);
};
