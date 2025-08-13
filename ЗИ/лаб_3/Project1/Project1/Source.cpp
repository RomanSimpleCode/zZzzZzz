#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <unordered_map>

// Определим множество возможных операций
enum Operation {
    READ,
    WRITE,
    CHANGE
};

// Определим множество атрибутов безопасности
enum SecurityLevel {
    NONCONFIDENTIAL = 0,
    CONFIDENTIAL = 1,
    SECRET = 2,
    TOPSECRET = 3
};

// Функция для генерации случайного числа в диапазоне [min, max]
int getRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Функция для преобразования SecurityLevel в строку
std::string securityLevelToString(SecurityLevel level) {
    switch (level) {
    case NONCONFIDENTIAL: return "NONCONFIDENTIAL";
    case CONFIDENTIAL: return "CONFIDENTIAL";
    case SECRET: return "SECRET";
    case TOPSECRET: return "TOPSECRET";
    default: return "UNKNOWN";
    }
}

// Функция для проверки прав доступа
bool checkAccess(SecurityLevel subjectLevel, SecurityLevel objectLevel, Operation op) {
    if (op == READ) {
        return objectLevel <= subjectLevel;
    }
    else if (op == WRITE) {
        return objectLevel >= subjectLevel;
    }
    return false;
}

int main() {
    std::setlocale(LC_ALL, "RU");

    // Количество субъектов и объектов
    const int numSubjects = 6;
    const int numObjects = 5;

    // Идентификаторы пользователей
    std::vector<std::string> subjects = { "Admin", "Roman", "Ivan", "Sergey", "Boris", "Anna" };

    // Инициализация генератора случайных чисел
    srand(time(0));

    // Присвоение объектам уровней конфиденциальности
    std::vector<SecurityLevel> objectLevels(numObjects);
    for (int i = 0; i < numObjects; ++i) {
        objectLevels[i] = static_cast<SecurityLevel>(getRandom(NONCONFIDENTIAL, TOPSECRET));
    }

    // Присвоение субъектам уровней допуска
    std::unordered_map<std::string, SecurityLevel> subjectLevels;
    for (const auto& subject : subjects) {
        if (subject == "Admin") {
            subjectLevels[subject] = TOPSECRET;
        }
        else {
            subjectLevels[subject] = static_cast<SecurityLevel>(getRandom(NONCONFIDENTIAL, TOPSECRET));
        }
    }

    // Вывод модели БЛМ
    std::cout << "OBJECTS:" << std::endl;
    for (int i = 0; i < numObjects; ++i) {
        std::cout << "Object " << i + 1 << " : " << securityLevelToString(objectLevels[i]) << std::endl;
    }

    std::cout << "SUBJECTS:" << std::endl;
    for (const auto& subject : subjects) {
        std::cout << subject << " : " << securityLevelToString(subjectLevels[subject]) << std::endl;
    }

    // Основной цикл программы
    while (true) {
        std::string user;
        std::cout << "Login: ";
        std::cin >> user;

        if (subjectLevels.find(user) == subjectLevels.end()) {
            std::cout << "Неверный идентификатор пользователя. Попробуйте снова." << std::endl;
            continue;
        }

        std::string command;
        while (true) {
            std::cout << "Command> ";
            std::cin >> command;

            if (command == "quit") {
                break;
            }
            else if (command == "read" || command == "write") {
                int objNum;
                std::cout << "At what object? ";
                std::cin >> objNum;

                if (objNum < 1 || objNum > numObjects) {
                    std::cout << "Неверный номер объекта." << std::endl;
                    continue;
                }

                SecurityLevel objectLevel = objectLevels[objNum - 1];
                SecurityLevel subjectLevel = subjectLevels[user];

                if (command == "read") {
                    if (checkAccess(subjectLevel, objectLevel, READ)) {
                        std::cout << "Read success" << std::endl;
                    }
                    else {
                        std::cout << "Read denied" << std::endl;
                    }
                }
                else if (command == "write") {
                    if (checkAccess(subjectLevel, objectLevel, WRITE)) {
                        std::cout << "Write success" << std::endl;
                    }
                    else {
                        std::cout << "Write denied" << std::endl;
                    }
                }
            }
            else if (command == "change") {
                std::string newLevelStr;
                std::cout << "Enter CLASSIFICATION : ";
                std::cin >> newLevelStr;

                SecurityLevel newLevel;
                if (newLevelStr == "NONCONFIDENTIAL") {
                    newLevel = NONCONFIDENTIAL;
                }
                else if (newLevelStr == "CONFIDENTIAL") {
                    newLevel = CONFIDENTIAL;
                }
                else if (newLevelStr == "SECRET") {
                    newLevel = SECRET;
                }
                else if (newLevelStr == "TOPSECRET") {
                    newLevel = TOPSECRET;
                }
                else {
                    std::cout << "Неверный уровень конфиденциальности." << std::endl;
                    continue;
                }

                if (newLevel <= subjectLevels[user]) {
                    subjectLevels[user] = newLevel;
                    std::cout << user << " is " << securityLevelToString(newLevel) << std::endl;
                }
                else {
                    std::cout << "Change denied" << std::endl;
                }
            }
            else {
                std::cout << "Неверная команда." << std::endl;
            }
        }
    }

    return 0;
}
