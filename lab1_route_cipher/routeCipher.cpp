#include "routeCipher.h"
#include <vector>
#include <string>
#include <stdexcept> // <- Уже есть, но пусть будет

using namespace std;

RouteCipher::RouteCipher(int k) {
    // Используем cipher_error вместо std::invalid_argument
    if (k <= 0) {
        throw cipher_error("Ключ (количество столбцов) должен быть положительным числом");
    }
    key = k;
}

std::string RouteCipher::encrypt(const std::string& text) {
    // Валидация текста
    if (text.empty()) {
        throw cipher_error("Текст не может быть пустым");
    }

    int rows = (text.length() + key - 1) / key;
    vector<vector<char>> table(rows, vector<char>(key, ' '));

    // Заполняем таблицу слева направо, сверху вниз
    for (size_t i = 0; i < text.length(); i++) {
        int row = i / key;
        int col = i % key;
        table[row][col] = text[i];
    }

    // Читаем по маршруту: сверху вниз, справа налево
    string result;
    for (int col = key - 1; col >= 0; col--) {
        for (int row = 0; row < rows; row++) {
            // Проверяем, что позиция была заполнена при записи
            if (row * key + col < static_cast<int>(text.length())) { // Приведение к int для избежания предупреждения
                result += table[row][col];
            }
        }
    }
    return result;
}

std::string RouteCipher::decrypt(const std::string& text) {
    // Валидация текста
    if (text.empty()) {
        throw cipher_error("Текст не может быть пустым");
    }

    int rows = (text.length() + key - 1) / key;
    vector<vector<char>> table(rows, vector<char>(key, ' '));

    // Заполняем таблицу по маршруту: сверху вниз, справа налево
    size_t index = 0;
    for (int col = key - 1; col >= 0; col--) {
        for (int row = 0; row < rows; row++) {
            // Заполняем только те ячейки, которые были заполнены при шифровании
            if (row * key + col < static_cast<int>(text.length())) { // Приведение к int
                if (index < text.length()) {
                    table[row][col] = text[index++];
                }
            }
        }
    }

    // Читаем слева направо, сверху вниз
    string result;
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < key; col++) {
            if (row * key + col < static_cast<int>(text.length())) { // Приведение к int
                result += table[row][col];
            }
        }
    }

    return result;
}
