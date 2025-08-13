#include <iostream>
#include <math.h>
#include <stdio.h>
#include <string>
#include <array>
#include <iomanip>

namespace constants {
	int cell_size{ 26 };
	int counter_cell_size{ 10 };
	int count_of_columns{ 10 };

	double x_0{ static_cast<double>(0.5) };
	double x_1{ static_cast<double>(0.51) };
	double x_2{ static_cast<double>(0.52) };
	double x_3{ static_cast<double>(0.53) };
	double x_4{ static_cast<double>(0.54) };
	double x_5{ static_cast<double>(0.55) };
}

double getDouble() {
	double number{};
	std::cout << "Введите x: ";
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
		return number;
	}
}

int fact(int n) { // Вычесление факториала
	if (n <= 1) {
		return 1;
	}
	else {
		return n * fact(n - 1);
	}
}

std::array<double, 2> P_I_5(double x) { // Первая интерполяционная формула Ньютона
	double q{ (x - 0.5) / 0.01 };
	return { (
		8.099029503194
		+ 0.006410626259 * q
		+ 0.000116516284 * q * (q - 1) / fact(2)
		- 0.000000569812 * q * (q - 1) * (q - 2) / fact(3)
		- 0.000000007136 * q * (q - 1) * (q - 2) * (q - 3) / fact(4)
		+ 0.000000000188 * q * (q - 1) * (q - 2) * (q - 3) * (q - 4) / fact(5)
		), q };
}

std::array<double, 2> P_II_5(double x) { // Вторая интерполяционная формула Ньютона
	double t{ (x - 0.55) / 0.01 };
	return { (
		8.132242063717
		+ 0.006873244167 * t
		+ 0.000114785628 * t * (t + 1) / fact(2)
		- 0.000000583896 * t * (t + 1) * (t + 2) / fact(3)
		- 0.000000006948 * t * (t + 1) * (t + 2) * (t + 3) / fact(4)
		+ 0.000000000188 * t * (t + 1) * (t + 2) * (t + 3) * (t + 4) / fact(5)
		), t };
}

double L_5(double x) { // Интерполяционная формула Лагранжа
	return (
		-674919125.2661667 * (x - 0.51) * (x - 0.52) * (x - 0.53) * (x - 0.54) * (x - 0.55)
		+ 3377266720.6054167 * (x - 0.5) * (x - 0.52) * (x - 0.53) * (x - 0.54) * (x - 0.55)
		- 6759972726.6633333 * (x - 0.5) * (x - 0.51) * (x - 0.53) * (x - 0.54) * (x - 0.55)
		+ 6765508634.1758333 * (x - 0.5) * (x - 0.51) * (x - 0.52) * (x - 0.54) * (x - 0.55)
		- 3385570341.4791667 * (x - 0.5) * (x - 0.51) * (x - 0.52) * (x - 0.53) * (x - 0.55)
		+ 677686838.6430833 * (x - 0.5) * (x - 0.51) * (x - 0.52) * (x - 0.53) * (x - 0.54)
		);
}

double getTheСlosestValue(double x, int mode) {
	std::array<double, 6> arr{
		std::abs(constants::x_0 - x),
		std::abs(constants::x_1 - x),
		std::abs(constants::x_2 - x),
		std::abs(constants::x_3 - x),
		std::abs(constants::x_4 - x),
		std::abs(constants::x_5 - x)
	};

	int min_index{ 0 };

	if (mode == 1) {

		for (int i{ 0 }; i < (arr.size()); i++) {
			if (arr[i] - arr[min_index] < 0 && !(std::abs(arr[i] - arr[min_index]) < pow(10, -8))) {
				min_index = i;
			}
		}
	}
	else if (mode == 2) {

		for (int i{ 0 }; i < (arr.size()); i++) {
			if (arr[i] - arr[min_index] < 0 || std::abs(arr[i] - arr[min_index]) < pow(10, -8)) {
				min_index = i;
			}
		}
	}
	else {
		return 1;
	}

	switch (min_index) {
	case 0:
		return constants::x_0;
	case 1:
		return constants::x_1;
	case 2:
		return constants::x_2;
	case 3:
		return constants::x_3;
	case 4:
		return constants::x_4;
	case 5:
		return constants::x_5;
	}
}

double y(double x) {
	return (5 * cbrt(4 + pow(x, 2)));
}

std::array<double, 2> y_derivative_P_I(double x) { // Формулы численного дифференцирования, основанные на 1ИНФН
	double x_s0{ getTheСlosestValue(x, 1) };
	double q{ (x - x_s0) / 0.01 };
	return { (
		(1 / 0.01f) * (
		   0.006410626259
		 + 0.000116516284 * (2 * q - 1) / fact(2)
		 - 0.000000569812 * (3 * pow(q, 2) - 6 * q + 2) / fact(3)
		 - 0.000000007136 * (4 * pow(q, 3) - 18 * pow(q, 2) + 22 * q - 6) / fact(4)
		 + 0.000000000188 * (5 * pow(q, 4) - 40 * pow(q, 3) + 105 * pow(q, 2) - 100 * q + 24) / fact(5))
	), q };
}

std::array<double, 2> y_derivative_P_II(double x) { // Формулы численного дифференцирования, основанные на 2ИНФН
	double x_sn{ getTheСlosestValue(x, 2) };
	double t{ (x - x_sn) / 0.01 };

	return { (
		(1 / 0.01f) * (
			  0.006873244167
			+ 0.000114785628 * (2 * t + 1) / fact(2)
			- 0.000000583896 * (3 * pow(t, 2) + 6 * t + 2) / fact(3)
			- 0.000000006948 * (4 * pow(t, 3) + 18 * pow(t, 2) + 22 * t + 6) / fact(4)
			+ 0.000000000188 * (5 * pow(t, 4) + 40 * pow(t, 3) + 105 * pow(t, 2) + 100 * t + 24) / fact(5)
			)
		), t };
}

double y_derivative(double x) {
	return (10 * x / (3 * cbrt(pow(x * x + 4, 2))));
}

void printFore(int counter_cell_size, int count_of_columns) {
	std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
	for (int i{ 1 }; i < count_of_columns; i++) {
		std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
	}
	std::cout << "+\n";
}

void printInterpolationHeaderI() {
	std::cout << "Первая интерполяционная формула Ньютона" << std::endl;
	printFore(constants::counter_cell_size, 5);
	std::cout << "|" << std::setw(constants::counter_cell_size) << "x"
		<< "|" << std::setw(constants::cell_size) << "y(x)"
		<< "|" << std::setw(constants::cell_size) << "P_I_5(x)"
		<< "|" << std::setw(constants::cell_size) << "|y(x)-P_I_5(x)|"
		<< "|" << std::setw(constants::cell_size) << "q"
		<< "|" << std::endl;
	printFore(constants::counter_cell_size, 5);
}

void printInterpolationHeaderII() {
	std::cout << "Вторая интерполяционная формула Ньютона" << std::endl;
	printFore(constants::counter_cell_size, 5);
	std::cout << "|" << std::setw(constants::counter_cell_size) << "x"
		<< "|" << std::setw(constants::cell_size) << "y(x)"
		<< "|" << std::setw(constants::cell_size) << "P_II_5(x)"
		<< "|" << std::setw(constants::cell_size) << "|y(x)-P_II_5(x)|"
		<< "|" << std::setw(constants::cell_size) << "t"
		<< "|" << std::endl;
	printFore(constants::counter_cell_size, 5);
}

void printInterpolationHeaderL() {
	std::cout << "Интерполяционная формула Лагранжа" << std::endl;
	printFore(constants::counter_cell_size, 4);
	std::cout << "|" << std::setw(constants::counter_cell_size) << "x"
		<< "|" << std::setw(constants::cell_size) << "y(x)"
		<< "|" << std::setw(constants::cell_size) << "L_5_(x)"
		<< "|" << std::setw(constants::cell_size) << "|y(x)-L_5(x)|"
		<< "|" << std::endl;
	printFore(constants::counter_cell_size, 4);
}

void printDerivativeHeaderI() {
	std::cout << "Численное дифференцирование основанное на Первой интерполяционной формуле Ньютона" << std::endl;
	printFore(constants::counter_cell_size, 6);
	std::cout << "|" << std::setw(constants::counter_cell_size) << "x"
		<< "|" << std::setw(constants::cell_size) << "y'(x)"
		<< "|" << std::setw(constants::cell_size) << "~x_0"
		<< "|" << std::setw(constants::cell_size) << "P_5_I'(x)"
		<< "|" << std::setw(constants::cell_size) << "|y'(x)-P_5_I'(x)|"
		<< "|" << std::setw(constants::cell_size) << "q"
		<< "|" << std::endl;
	printFore(constants::counter_cell_size, 6);
}

void printDerivativeHeaderII() {
	std::cout << "Численное дифференцирование основанное на Второй интерполяционной формуле Ньютона" << std::endl;
	printFore(constants::counter_cell_size, 6);
	std::cout << "|" << std::setw(constants::counter_cell_size) << "x"
		<< "|" << std::setw(constants::cell_size) << "y'(x)"
		<< "|" << std::setw(constants::cell_size) << "~x_n"
		<< "|" << std::setw(constants::cell_size) << "P_5_II'(x)"
		<< "|" << std::setw(constants::cell_size) << "|y'(x)-P_5_II'(x)|"
		<< "|" << std::setw(constants::cell_size) << "t"
		<< "|" << std::endl;
	printFore(constants::counter_cell_size, 6);
}

void printInterpolationTable(std::array<double, 3> arr) {

	printInterpolationHeaderI();
	for (int i{}; i < arr.size(); i++) {
		double y_i{ y(arr[i]) };
		std::array<double, 2> P_I = P_I_5(arr[i]);
		std::cout << "|" << std::setw(constants::counter_cell_size) << arr[i]
			<< "|" << std::setw(constants::cell_size) << y_i
			<< "|" << std::setw(constants::cell_size) << P_I[0]
			<< "|" << std::setw(constants::cell_size) << abs(y_i - P_I[0])
			<< "|" << std::setw(constants::cell_size) << P_I[1]
			<< "|" << std::endl;
		printFore(constants::counter_cell_size, 5);
	}

	printInterpolationHeaderII();
	for (int i{}; i < arr.size(); i++) {
		double y_i{ y(arr[i]) };
		std::array<double, 2> P_II = P_II_5(arr[i]);
		std::cout << "|" << std::setw(constants::counter_cell_size) << arr[i]
			<< "|" << std::setw(constants::cell_size) << y_i
			<< "|" << std::setw(constants::cell_size) << P_II[0]
			<< "|" << std::setw(constants::cell_size) << abs(y_i - P_II[0])
			<< "|" << std::setw(constants::cell_size) << P_II[1]
			<< "|" << std::endl;
		printFore(constants::counter_cell_size, 5);
	}

	printInterpolationHeaderL();
	for (int i{}; i < arr.size(); i++) {
		double y_i{ y(arr[i]) };
		double L = L_5(arr[i]);
		std::cout << "|" << std::setw(constants::counter_cell_size) << arr[i]
			<< "|" << std::setw(constants::cell_size) << y_i
			<< "|" << std::setw(constants::cell_size) << L
			<< "|" << std::setw(constants::cell_size) << abs(y_i - L)
			<< "|" << std::endl;
		printFore(constants::counter_cell_size, 4);
	}
}

void printDerivativeTables(std::array<double, 3> arr) {
	printDerivativeHeaderI();
	for (int i{}; i < arr.size(); i++) {
		double closestValue{ getTheСlosestValue(arr[i], 1) };
		double y_derv{ y_derivative(arr[i]) };
		std::array<double, 2> y_derv_P_I = y_derivative_P_I(arr[i]);
		std::cout << "|" << std::setw(constants::counter_cell_size) << arr[i]
			<< "|" << std::setw(constants::cell_size) << y_derv
			<< "|" << std::setw(constants::cell_size) << closestValue
			<< "|" << std::setw(constants::cell_size) << y_derv_P_I[0]
			<< "|" << std::setw(constants::cell_size) << abs(y_derv - y_derv_P_I[0])
			<< "|" << std::setw(constants::cell_size) << y_derv_P_I[1]
			<< "|" << std::endl;
		printFore(constants::counter_cell_size, 6);
	}

	printDerivativeHeaderII();
	for (int i{}; i < arr.size(); i++) {
		double closestValue{ getTheСlosestValue(arr[i], 2) };
		double y_derv{ y_derivative(arr[i]) };
		std::array<double, 2> y_derv_P_II = y_derivative_P_II(arr[i]);
		std::cout << "|" << std::setw(constants::counter_cell_size) << arr[i]
			<< "|" << std::setw(constants::cell_size) << y_derv
			<< "|" << std::setw(constants::cell_size) << closestValue
			<< "|" << std::setw(constants::cell_size) << y_derv_P_II[0]
			<< "|" << std::setw(constants::cell_size) << abs(y_derv - y_derv_P_II[0])
			<< "|" << std::setw(constants::cell_size) << y_derv_P_II[1]
			<< "|" << std::endl;
		printFore(constants::counter_cell_size, 6);
	}
}

void  interpolationTables() {
	std::setlocale(LC_ALL, "ru");
	std::cout.precision(16);
	std::array<double, 3> arr{ getDouble(), getDouble(), getDouble() };
	printInterpolationTable(arr);
	printDerivativeTables(arr);
}

int main() {
	interpolationTables();
	return 1;
}
