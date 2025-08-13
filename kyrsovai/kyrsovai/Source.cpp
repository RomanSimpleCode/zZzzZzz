#include "functionsG.h"
#include "functionsH.h"

void print_system_A() {
	system("cls");
	for (size_t i = 0; i < 4; i++) {
		for (size_t j = 0; j < 4; j++) {
			if (matrix_A[i][j] != 0) {
				if (j != 0) {
					if (matrix_A[i][j] > 0) std::cout << " + ";
					else std::cout << " - ";
				}
				if (abs(matrix_A[i][j]) != 1) std::cout << abs(matrix_A[i][j]) << "x" << j + 1;
				else std::cout << "x" << j + 1;
			}
		}
		std::cout << " = " << matrix_b[i] << std::endl;
	}

	std::cout << std::endl << std::endl;
	system("pause");
	return;
}

bool menu() {
	int choice{ 0 };
	while (true) {
		system("cls");
		std::cout << "Меню:" << std::endl
			<< "1) Вывод системы;" << std::endl
			<< "2) Решение методом Гаусса;" << std::endl
			<< "3) Решение схемой Халецкого"
			<< std::endl << "4) Выход" << std::endl;
		std::cin >> choice;

		switch (choice) {
		case 1:
			print_system_A();
			break;
		case 2:
			method_Gauss();
			break;
		case 3:
			method_Khaletsky();
			break;
		case 4:
			return false;
		default:
			break;
		}
	}

	return true;
}

void main() {
	setlocale(LC_ALL, "RU");

	menu();

	return;
}