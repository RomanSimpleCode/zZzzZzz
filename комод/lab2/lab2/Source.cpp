#include <iostream>
#include <math.h>
#include <iomanip>
#include <vector>
#include <string>
#include <fstream>

namespace constants {
	int cell_size{ 16 };
	int counter_cell_size{ 4 };
	int count_of_columns{ 4 };
	int count_of_columns_2{ 7 };
}

double f_0(double x) { return 370231.f * x / 25.f - 90676.f * sqrt(x) / 25.f + 1199 * sqrt(55) / (25 * 4 * sqrt(2)) + 30851.f / 200.f; }

double f_1(double x) { return 370231.f / 25.f - 45338 / (25 * sqrt(x)); }

double f_2(double x) { return 22669.f / (25 * pow(x, 1.5)); }

double max{ 0.025f };
double min{ 0.015f };

bool doubleEquals(double a, double b, double epsilon = 1e-9) {
	return abs(a - b) < epsilon;
}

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
		if (!doubleEquals(number, min) && !doubleEquals(number, max)) {
			if ((number < min || number > max)) {
				std::cout << "error: number >= max или number <= min" << std::endl;
				std::cout << "Ввод: ";
				continue;
			}
			else {
				return number;
			}
		}
		else {
			return number;
		}
	}
}

bool calculationByIterativeMethods(double x_0, double E) {
	double current_x{ x_0 };
	double next_x{};
	unsigned int k{};

	current_x = x_0;
	std::cout << "Решение методом Ньютона." << std::endl;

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

	if (f_0(current_x) * f_2(current_x) > 0 && !doubleEquals(f_0(current_x) * f_2(current_x), 0)) {
		next_x = 0;
		k = 0;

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
			<< "\nЗначение ф-ии: " << f_0(current_x) << "\nЗначение второй производной: " << f_2(current_x) << "\nТ.е: f(x_0)*f''(x_0) < 0\n" << std::endl;
	}
	return true;
}


int main() {
	std::setlocale(LC_ALL, "ru");
	while (true) {
		std::cout << "Введите x_0 из отрезка [" << min << "; " << max << "]: ";
		std::cout << std::fixed;
		double x_0{ getNumberFromConsole(min, max) };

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