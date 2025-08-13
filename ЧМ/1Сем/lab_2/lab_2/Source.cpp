#include <iostream>
#include <math.h>
#include <iomanip>
#include <vector>
#include <string>

namespace constants {
	int cell_size{ 16 };
	int counter_cell_size{ 4 };
	int count_of_columns{ 4 };
	int count_of_columns_2{ 7 };
}

double f_0(double x) { return exp(-x) - x - 2; }
double f_1(double x) { return -exp(-x) - 1; }
double f_2(double x) { return exp(-x); }
double max{ 0 };
double min{ -1 };

double getNumberFromConsole(double min, double max) {
	double number{};
	std::string string{};

	while (true) {
		std::getline(std::cin, string);
		try {
			number = std::stod(string);
		}
		catch (std::invalid_argument) {
			std::cout << "error: Invalid argument!" << std::endl;
			std::cout << "Ввод: ";
			continue;
		}
		catch (std::out_of_range) {
			std::cout << "error: Out of range!" << std::endl;
			std::cout << "Ввод: ";
			continue;
		}

		if (number > max || number < min) {
			std::cout << "error: number >= max или number <= min" << std::endl;
			std::cout << "Ввод: ";
			continue;
		}
		else {
			return number;
		}
	}
}

void printTableHeader() {
	std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
	for (int i{ 0 }; i < constants::count_of_columns; i++) {
		std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
	}
	std::cout << "+" << std::endl;

	std::cout << "|" << std::setw(constants::counter_cell_size) << "k+1"
		<< "|" << std::setw(constants::cell_size) << "x_k"
		<< "|" << std::setw(constants::cell_size) << "x_(k+1)"
		<< "|" << std::setw(constants::cell_size) << "|x_(k+1) - x_k|"
		<< "|" << std::setw(constants::cell_size) << "|f(x_(k+1))|"
		<< "|" << std::endl;

	std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
	for (int i{ 0 }; i < constants::count_of_columns; i++) {
		std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
	}
	std::cout << "+" << std::endl;
}

bool calculationByIterativeMethods(double x_0, double E) {
	double current_x{ x_0 };
	double next_x{};
	unsigned int k{};

	std::cout << "Решение методом простых итераций." << std::endl;
	printTableHeader();

	while (true) {

		next_x = current_x + (0.3) * f_0(current_x);

		std::cout << "|" << std::setw(constants::counter_cell_size) << k + 1
			<< "|" << std::setw(constants::cell_size) << current_x
			<< "|" << std::setw(constants::cell_size) << next_x
			<< "|" << std::setw(constants::cell_size) << abs(next_x - current_x)
			<< "|" << std::setw(constants::cell_size) << abs(f_0(next_x))
			<< "|" << std::endl;

		if ((abs(next_x - current_x) <= E) && abs(f_0(next_x)) <= E) {
			break;
		}
		k += 1;
		current_x = next_x;
	}
	std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
	for (int i{ 0 }; i < constants::count_of_columns; i++) {
		std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
	}
	std::cout << "+" << std::endl;


	current_x = x_0;

	if (f_0(current_x) * f_2(current_x) > 0) {
		next_x = 0;
		k = 0;

		std::cout << "Решение методом Ньютона." << std::endl;
		printTableHeader();

		while (true) {

			next_x = current_x - (f_0(current_x) / f_1(current_x));

			std::cout << "|" << std::setw(constants::counter_cell_size) << k + 1
				<< "|" << std::setw(constants::cell_size) << current_x
				<< "|" << std::setw(constants::cell_size) << next_x
				<< "|" << std::setw(constants::cell_size) << abs(next_x - current_x)
				<< "|" << std::setw(constants::cell_size) << abs(f_0(next_x))
				<< "|" << std::endl;

			if ((abs(next_x - current_x) <= E) && (abs(f_0(next_x)) <= E)) {
				break;
			}
			k += 1;
			current_x = next_x;
		}
		std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
		for (int i{ 0 }; i < constants::count_of_columns; i++) {
			std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
		}
		std::cout << "+" << std::endl;
	}
	else {
		std::cout << "Не выполняется достаточное условие сходимости метода Ньютона!"
			<< "\nЗначение ф-ии: " << f_0(current_x) << "\nЗначение второй производной: " << f_2(current_x) << "\n" << std::endl;
	}
	
	current_x = x_0;
	next_x = 0;
	k = 0;

	if (f_0(current_x) * f_2(current_x) > 0)
	{
		x_0 = -1.0;
		std::cout << "Решение модифицированным методом Ньютона." << std::endl;
		printTableHeader();

		while (true) {

			next_x = current_x - (f_0(current_x) / f_1(x_0));

			std::cout << "|" << std::setw(constants::counter_cell_size) << k + 1
				<< "|" << std::setw(constants::cell_size) << current_x
				<< "|" << std::setw(constants::cell_size) << next_x
				<< "|" << std::setw(constants::cell_size) << abs(next_x - current_x)
				<< "|" << std::setw(constants::cell_size) << abs(f_0(next_x))
				<< "|" << std::endl;

			if ((abs(next_x - current_x) <= E) && (abs(f_0(next_x)) <= E)) {
				break;
			}
			k += 1;
			current_x = next_x;
		}
		std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
		for (int i{ 0 }; i < constants::count_of_columns; i++) {
			std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
		}
		std::cout << "+" << std::endl;
	}
	else {
		std::cout << "Не выполняется достаточное условие сходимости модифицированного метода Ньютона!"
			<< "\nЗначение ф-ии: " << f_0(current_x) << "\nЗначение второй производной: " << f_2(current_x) << "\n" << std::endl;
	}

	return true;
}


int main() {
	std::setlocale(LC_ALL, "ru");
	while (true) {
		std::cout << "Введите x_0 из отрезка [-1;0]: ";
		std::cout << std::fixed;
		double x_0{ getNumberFromConsole(min, max) };

		std::cout << "Значение e = 10^(-3)" << std::endl;
		std::cout.precision(8);
		calculationByIterativeMethods(x_0, 0.001);

		std::cout.precision(8);
		std::cout << "Значение e = 10^(-5)" << std::endl;
		calculationByIterativeMethods(x_0, 0.00001);

		while (true) {
			std::cout << "\nПродолжить(y/n): ";
			std::string str;
			std::getline(std::cin, str);
			if (str == "n") {
				return 1;
			}
			if (str == "y") {
				break;
			}
		}
	}
	return 1;
}