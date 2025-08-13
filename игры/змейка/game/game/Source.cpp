#include <iostream>
#include <string>

#define const_A 0
#define const_B 999

class Pole
{
public:
	Pole() {
		for (size_t i = 1; i < 27; i++) {
			for (size_t j = 1; j < 59; j++) {
				
				pole[i][j] = "1";
			}
		}
		pole[0][0], pole[27][59] = "/";
		pole[27][59] = "'\'";
	}

	~Pole() {}

	void print() {
		system("cls");
		for (size_t i = 0; i < 28; i++) {
			for (size_t j = 0; j < 60; j++) {
				std::cout << pole[i][j];
			}
			std::cout << std::endl;
		}
	}

private:
	std::string pole[28][60]{};

	
};

int checkInteger(int a = 0, int b = 0) {
	if (a == 0 && b == 0) a = const_A, b = const_B;

	std::string buff{}; // Для проверки
	bool replay{ 0 }; // Повтор
	while (true) {
		replay = 0;
		std::cin >> buff; // Записываем введенный элемент

		for (size_t i = 0; i < buff.length(); i++) { // Проверка на вводимость integer
			if (!(48 <= buff[i] && 57 >= buff[i])) {
				replay = 1; // если не найдётся int в элементе, то делаем повтор
				break;
			}
		}
		if (!replay) // Если не надо повторять
			if (a <= std::stoi(buff) && std::stoi(buff) <= b) // Проверка на то, что указанное число x из a < x < b диапозона
				return std::stoi(buff); // Возврат этого числа 
		std::cout << "Ошибка, повторите ввод" << std::endl; // Сообщение о некорректном вводе
	}
}

void game_start() {
	Pole pole;
	pole.print();
	std::cout << ">>>>" << std::endl;
	int jj = checkInteger();
}

bool menu() {
	std::cout
		<< "1) Начать игру" << std::endl
		<< "2) Нынешнмй рекорд" << std::endl
		<< "3) Выход" << std::endl;
	int choise = checkInteger(1, 3);

	switch (choise)
	{
	case 1:
		game_start();
	case 2:

	case 3:
		return false;
	default:
		return false;
	}
}

int main() {
	setlocale(LC_ALL, "Ru");
	if (menu()) return 0;
}