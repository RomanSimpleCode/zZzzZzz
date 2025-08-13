#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <ctime>
#include <cstdlib>
#include <algorithm>

// Определим множество возможных операций
enum Operation {
    READ = 4,
    WRITE = 2,
    TRANSFER = 1
};

// Функция для генерации случайного числа в диапазоне [min, max]
int getRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Функция для преобразования Operation в строку
std::string operationToString(int op) {
    std::string result;
    if (op & READ) result += "Чтение, ";
    if (op & WRITE) result += "Запись, ";
    if (op & TRANSFER) result += "Передача прав, ";
    if (result.empty()) return "Полный запрет";
    if (op == 7) return "Полные права";
    return result.substr(0, result.size() - 2);
}

// Функция для проверки прав доступа
bool checkAccess(int access, Operation op) {
    return (access & op) == op;
}

// Функция для выполнения операции
void performOperation(std::unordered_map<std::string, int>& accessMatrix, const std::string& user, const std::string& obj, Operation op) {
    if (checkAccess(accessMatrix[user + obj], op)) {
        std::cout << "Операция прошла успешно" << std::endl;
    }
    else {
        std::cout << "Отказ в выполнении операции. У Вас нет прав для ее осуществления" << std::endl;
    }
}

// Функция для передачи прав
void grantAccess(std::unordered_map<std::string, int>& accessMatrix, const std::string& fromUser, const std::string& toUser, const std::string& obj, Operation op) {
    if (checkAccess(accessMatrix[fromUser + obj], op) && checkAccess(accessMatrix[fromUser + obj], TRANSFER)) {
        accessMatrix[toUser + obj] |= op;
        std::cout << "Операция прошла успешно" << std::endl;
    }
    else {
        std::cout << "Отказ в выполнении операции. У Вас нет прав для ее осуществления" << std::endl;
    }
}

int main() {
    std::setlocale(LC_ALL, "RU");

    // Количество субъектов и объектов
    const int numSubjects = 6;
    const int numObjects = 5;

    // Идентификаторы пользователей
    std::vector<std::string> subjects = { "Roman", "Ivan", "Sergey", "Boris", "Anna", "Dmitry" };

    // Инициализация генератора случайных чисел
    srand(time(0));

    // Создание матрицы доступа
    std::unordered_map<std::string, int> accessMatrix;

    // Заполнение матрицы доступа
    for (const auto& subject : subjects) {
        for (int j = 0; j < numObjects; ++j) {
            std::string obj = "Объект_" + std::to_string(j + 1);
            if (subject == "Roman") { // Предположим, что "Roman" является администратором
                accessMatrix[subject + obj] = 7;
            }
            else {
                accessMatrix[subject + obj] = getRandom(0, 7);
            }
        }
    }

    // Основной цикл программы
    while (true) {
        std::string user;
        std::cout << "User: ";
        std::cin >> user;

        if (std::find(subjects.begin(), subjects.end(), user) == subjects.end()) {
            std::cout << "Неверный идентификатор пользователя. Попробуйте снова." << std::endl;
            continue;
        }

        std::cout << "Идентификация прошла успешно, добро пожаловать в систему" << std::endl;
        std::cout << "Перечень Ваших прав:" << std::endl;

        for (int j = 0; j < numObjects; ++j) {
            std::string obj = "Объект_" + std::to_string(j + 1);
            std::cout << obj << ":\t" << operationToString(accessMatrix[user + obj]) << std::endl;
        }

        std::string command;
        while (true) {
            std::cout << "Жду ваших указаний > ";
            std::cin >> command;

            if (command == "quit") {
                std::cout << "Работа пользователя " << user << " завершена. До свидания." << std::endl;
                break;
            }
            else if (command == "read" || command == "write" || command == "grant") {
                int objNum;
                std::cout << "Над каким объектом производится операция? ";
                std::cin >> objNum;

                if (objNum < 1 || objNum > numObjects) {
                    std::cout << "Неверный номер объекта." << std::endl;
                    continue;
                }

                std::string obj = "Объект_" + std::to_string(objNum);

                if (command == "read") {
                    performOperation(accessMatrix, user, obj, READ);
                }
                else if (command == "write") {
                    performOperation(accessMatrix, user, obj, WRITE);
                }
                else if (command == "grant") {
                    std::string opStr;
                    std::cout << "Какое право передается? ";
                    std::cin >> opStr;

                    Operation op;
                    if (opStr == "read") {
                        op = READ;
                    }
                    else if (opStr == "write") {
                        op = WRITE;
                    }
                    else {
                        std::cout << "Неверное право." << std::endl;
                        continue;
                    }

                    std::string toUser;
                    std::cout << "Какому пользователю передается право? ";
                    std::cin >> toUser;

                    if (std::find(subjects.begin(), subjects.end(), toUser) == subjects.end()) {
                        std::cout << "Неверный идентификатор пользователя." << std::endl;
                        continue;
                    }

                    grantAccess(accessMatrix, user, toUser, obj, op);
                }
            }
            else {
                std::cout << "Неверная команда." << std::endl;
            }
        }
    }

    return 0;
}
