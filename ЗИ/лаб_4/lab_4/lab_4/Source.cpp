#include <iostream>
#include <string>
#include <vector>
#include <locale>
#include <codecvt>

// Шифрование
std::wstring encrypt(const std::wstring& plaintext, const std::vector<int>& key) {
    int keyLength = key.size();
    int textLength = plaintext.length();
    int rows = (textLength + keyLength - 1) / keyLength;

    // Дополняем текст пробелами, если необходимо
    std::wstring paddedText = plaintext;
    paddedText.resize(rows * keyLength, L' ');

    std::wstring ciphertext;

    for (int i = 0; i < keyLength; ++i) {
        int col = key[i] - 1; // Переводим ключ в индекс (начиная с 0)
        for (int row = 0; row < rows; ++row) {
            ciphertext += paddedText[row * keyLength + col];
        }
    }

    return ciphertext;
}

// Дешифрование
std::wstring decrypt(const std::wstring& ciphertext, const std::vector<int>& key) {
    int keyLength = key.size();
    int textLength = ciphertext.length();
    int rows = textLength / keyLength;

    std::wstring plaintext(rows * keyLength, L' ');

    for (int i = 0; i < keyLength; ++i) {
        int col = key[i] - 1; // Переводим ключ в индекс (начиная с 0)
        for (int row = 0; row < rows; ++row) {
            plaintext[row * keyLength + col] = ciphertext[i * rows + row];
        }
    }

    // Убираем добавленные пробелы
    plaintext.erase(plaintext.find_last_not_of(L' ') + 1);

    return plaintext;
}

int main() {
    // Настройка локали для поддержки русского языка
    std::locale::global(std::locale(""));
    std::wcout.imbue(std::locale(""));
    std::wcin.imbue(std::locale(""));

    std::wstring plaintext;
    std::vector<int> key = { 6, 3, 2, 5, 1, 4 };

    // Ввод текста с консоли
    std::wcout << L"Введите текст для шифрования: ";
    std::getline(std::wcin, plaintext);

    // Шифрование
    std::wstring ciphertext = encrypt(plaintext, key);
    std::wcout << std::endl << L"Зашифрованный текст: " << ciphertext << std::endl;

    // Дешифрование
    std::wstring decryptedText = decrypt(ciphertext, key);
    std::wcout << std::endl << L"Расшифрованный текст: " << decryptedText << std::endl;

    return 0;
}