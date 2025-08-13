#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <algorithm>


std::vector<std::pair<char, int>> countCharacters(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл: " << filename << std::endl;
        return {};
    }

    std::map<char, int> charCount;
    char ch;

    while (file.get(ch)) {
        charCount[ch]++;
    }
    file.close();

    std::vector<std::pair<char, int>> charVector(charCount.begin(), charCount.end());

    std::sort(charVector.begin(), charVector.end(), [](const std::pair<char, int>& a, const std::pair<char, int>& b) {
        return a.second > b.second;
        });

    return charVector;
}

void decryptText(const std::string& originalFile, const std::string& outputFile, const std::string& encFile) {
    std::vector<std::pair<char, int>> originalFreq = countCharacters(originalFile);
    std::vector<std::pair<char, int>> openFreq = countCharacters(encFile);

    std::ofstream outputFileStream(outputFile);
    if (!outputFileStream.is_open()) {
        std::cerr << "Не удалось открыть файл для записи." << std::endl;
        return;
    }

    for (size_t i = 0; i < std::min(originalFreq.size(), openFreq.size()); ++i) {
        outputFileStream << originalFreq[i].first << "(" << originalFreq[i].second << ")" << " : " << openFreq[i].first << "(" << openFreq[i].second << ")" << std::endl;
    }

    std::vector<char> originalChars;
    std::vector<char> openChars;
    for (size_t i = 0; i < std::min(originalFreq.size(), openFreq.size()); ++i) {
        originalChars.push_back(originalFreq[i].first);
        openChars.push_back(openFreq[i].first);
    }

    std::ifstream encryptedFileStream(encFile);
    if (!encryptedFileStream.is_open()) {
        std::cerr << "Не удалось открыть файл для чтения." << std::endl;
        return;
    }

    char ch;
    while (encryptedFileStream.get(ch)) {
        auto it = std::find(openChars.begin(), openChars.end(), ch);
        if (it != openChars.end()) {
            size_t index = std::distance(openChars.begin(), it);
            outputFileStream << originalChars[index];
        }
        else {

            outputFileStream << ch;
        }
    }

    encryptedFileStream.close();
    outputFileStream.close();
}

int main() {
    std::setlocale(LC_ALL, "RU");

    std::string originalFile = "opentext.txt";
    std::string outputFile = "decrypted.txt";
    std::string encFile = "encrypt4.txt";

    decryptTex  t(originalFile, outputFile, encFile);

    std::cout << "Результат записан в " << outputFile << std::endl << std::endl;

    return 0;
}