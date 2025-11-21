#include <iostream>
#include <locale>
#include <codecvt>
#include "modAlphaCipher.h"

using namespace std;

// std::wstring string_to_wstring(const std::string& str) // <- Убираем, если не используется
// {
//     std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
//     return converter.from_bytes(str);
// }
//
// std::string wstring_to_string(const std::wstring& wstr) // <- Убираем, если не используется
// {
//     std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
//     return converter.to_bytes(wstr);
// }

void check_ru(const wstring& text, const wstring& key)
{
    try {
        modAlphaCipher cipher(key); // <- Может выбросить cipher_error
        wstring encrypted = cipher.encrypt(text); // <- Может выбросить cipher_error
        wstring decrypted = cipher.decrypt(encrypted); // <- Может выбросить cipher_error

        wcout << L"Ключ: " << key << endl;
        wcout << L"Текст: " << text << endl;
        wcout << L"Зашифровано: " << encrypted << endl;
        wcout << L"Расшифровано: " << decrypted << endl;

        if (text == decrypted)
            wcout << L"УСПЕХ" << endl;
        else
            wcout << L"ОШИБКА (не совпадает текст)" << endl;
        wcout << L"-------------------" << endl;
    } catch (const cipher_error& e) {
        wcerr << L"ОШИБКА ШИФРАТОРА: " << e.what() << endl;
        wcout << L"-------------------" << endl;
    } catch (const exception& e) { // Общий catch, если вдруг что-то другое
        wcerr << L"НЕИЗВЕСТНАЯ ОШИБКА: " << e.what() << endl;
        wcout << L"-------------------" << endl;
    }
}

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    std::locale::global(std::locale("ru_RU.UTF-8"));
    std::wcout.imbue(std::locale("ru_RU.UTF-8"));

    // Позитивные тесты
    check_ru(L"ПРИВЕТ", L"КЛЮЧ");
    check_ru(L"ПРОГРАММИРОВАНИЕ", L"ШИФР");
    check_ru(L"ТЕСТ", L"А");
    check_ru(L"ПРИВЕТ МИР", L"КЛЮЧ"); // Проверим пробелы
    check_ru(L"ТЕКСТ С ПРОБЕЛАМИ", L"СЕКРЕТНЫЙКЛЮЧ");

    // Негативные тесты
    wcout << L"\n--- Тесты с ошибками ---" << endl;
    check_ru(L"ПРИВЕТ", L""); // Пустой ключ
    check_ru(L"ПРИВЕТ", L"КЛЮЧ123"); // Недопустимые символы в ключе (цифры)
    check_ru(L"ПРИВЕТ", L"КЛЮЧ,"); // Недопустимые символы в ключе (запятая)
    check_ru(L"123", L"КЛЮЧ"); // Недопустимые символы в тексте, после удаления - пусто
    check_ru(L"", L"КЛЮЧ"); // Пустой текст (после валидации)
    check_ru(L"ПРИВЕТ", L"КЛЮЧ"); // Этот пройдёт
    // Проверка дешифрования с недопустимым символом
    try {
        modAlphaCipher cipher(L"КЛЮЧ");
        // Зашифруем что-то, а потом вручную "испортим" шифротекст
        wstring encrypted = cipher.encrypt(L"ТЕСТ");
        wstring corrupted_cipher = encrypted;
        if (!corrupted_cipher.empty()) {
            corrupted_cipher[0] = L'!'; // Добавим недопустимый символ
        }
        wstring decrypted = cipher.decrypt(corrupted_cipher); // <- Должно вызвать исключение
    } catch (const cipher_error& e) {
        wcerr << L"ОШИБКА ШИФРАТОРА (вручную испорченный шифротекст): " << e.what() << endl;
        wcout << L"-------------------" << endl;
    }

    return 0;
}
