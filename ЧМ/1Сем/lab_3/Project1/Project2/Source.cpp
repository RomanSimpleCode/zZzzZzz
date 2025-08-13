#include <iostream>
#include <iomanip>
#include <string>
// next_x, next_y
namespace constants {
	int cell_size{ 18 };
	int counter_cell_size{ 4 };
	int count_of_columns{ 9 };
}

double f_1(double x, double y) {
	return (sqrt(x) + y - 4.f);
}

double f_2(double x, double y) {
	return (8 * sqrt(x) + y * y - 20.f);
}

double getNumberFromConsole() {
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
		return number;
	}
}

void printFirstTableHeader() {

	std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
	for (int i{ 1 }; i < constants::count_of_columns; i++) {
		std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
	}
	std::cout << "+" << std::endl;

	std::cout << "|" << std::setw(constants::counter_cell_size) << "k+1"
		<< "|" << std::setw(constants::cell_size) << "x_k"
		<< "|" << std::setw(constants::cell_size) << "y_k"
		<< "|" << std::setw(constants::cell_size) << "x_(k+1)"
		<< "|" << std::setw(constants::cell_size) << "y_(k+1)"
		<< "|" << std::setw(constants::cell_size) << "|x_(k+1) - x_k|"
		<< "|" << std::setw(constants::cell_size) << "|y_(k+1) - y_k|"
		<< "|" << std::setw(constants::cell_size) << "|f_1|"
		<< "|" << std::setw(constants::cell_size) << "|f_2|"
		<< "|" << std::endl;

	std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
	for (int i{ 1 }; i < constants::count_of_columns; i++) {
		std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
	}
	std::cout << "+" << std::endl;
}

void calculationByIterativeMethods(double x_0, double y_0, double e)
{
	double current_x{ x_0 };
	double current_y{ y_0 };

	double next_x{};
	double next_y{};
	unsigned int k{};

	//
	//Метод простых итераций 
	//
	std::cout << "\nРешение методом простых итераций." << std::endl;
	printFirstTableHeader();

	while (true)
	{
		if (current_x < 0) {
			std::cout << "\nИтерационный процесс окончен, так как x < 0." << std::endl;
			break;
		}

		if (current_y == 4) {
			std::cout << "\nИтерационный процесс окончен, так как y = 4." << std::endl;
			break;
		}

		next_x = current_x + (2.f * current_y * sqrt(current_x) / (current_y - 4.f)) * (sqrt(current_x) + current_y - 4.f) + (sqrt(current_x) / (4.f - current_y)) * (8.f * sqrt(current_x) + current_y * current_y - 20.f);

		next_y = current_y + (-4.f / (4.f - current_y)) * (sqrt(current_x) + current_y - 4.f) + (1.f / (8.f - 2.f * current_y)) * (8.f * sqrt(current_x) + current_y * current_y - 20.f);


		std::cout << "|" << std::setw(constants::counter_cell_size) << k + 1
			<< "|" << std::setw(constants::cell_size) << ("%.4f\n", current_x)
			<< "|" << std::setw(constants::cell_size) << ("%.4f\n", current_y)
			<< "|" << std::setw(constants::cell_size) << ("%.4f\n", next_x)
			<< "|" << std::setw(constants::cell_size) << ("%.4f\n", next_y)
			<< "|" << std::setw(constants::cell_size) << abs(next_x - current_x)
			<< "|" << std::setw(constants::cell_size) << abs(next_y - current_y)
			<< "|" << std::setw(constants::cell_size) << ("%.4f\n", abs(f_1(current_x, current_y)))
			<< "|" << std::setw(constants::cell_size) << ("%.4f\n", abs(f_2(current_x, current_y)))
			<< "|" << std::endl;

		if (
			(abs(next_x - current_x) <= e) &&
			(abs(next_y - current_y) <= e) &&
			(abs(sqrt(next_x) + next_y - 4) <= e) &&
			(abs(8 * sqrt(next_x) + pow(next_y, 2) - 20) <= e)
			)
		{
			std::cout << "Корни:\n";
			std::cout << "x = " << next_x << '\n';
			std::cout << "y = " << next_y << '\n';
			break;
		}

		k += 1;
		current_x = next_x;
		current_y = next_y;
	}
	std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
	for (int i{ 1 }; i < constants::count_of_columns; i++) {
		std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
	}
	std::cout << "+" << std::endl;

	//
	//Метод Ньютона
	//
	std::cout << "\nРешение методом Ньютона." << std::endl;
	printFirstTableHeader();
	k = 0;
	current_x = x_0;
	current_y = y_0;
	if (current_x == 0) {
		std::cout << "\nИтерационный процесс метода Ньютона окончен. Матрица Якоби является вырожденной!" << std::endl;
	}
	else {
		while (true)
		{
			if (current_x == current_y) {
				std::cout << "\nИтерационный процесс метода Ньютона окончен. Матрица Якоби является вырожденной!" << std::endl;
				break;
			}

			if (current_x < 0) {
				std::cout << "\nИтерационный процесс окончен, так как x < 0." << std::endl;
				break;
			}

			if (current_y == 4) {
				std::cout << "\nИтерационный процесс окончен, так как y = 4." << std::endl;
				break;
			}

			next_x = current_x - ((2.f * current_y * sqrt(current_x) / (current_y - 4.f)) * (sqrt(current_x) + (current_y - 4.f)) + (-sqrt(current_x) / (current_y - 4.f) * (8.f * sqrt(current_x) + current_y * current_y - 20.f)));

			next_y = current_y - ((-4.f / (current_y - 4.f)) * (sqrt(current_x) + current_y - 4.f) + (1.f / (2.f * current_y - 8.f)) * (8.f * sqrt(current_x) + current_y * current_y - 20.f));

			std::cout << "|" << std::setw(constants::counter_cell_size) << k + 1
				<< "|" << std::setw(constants::cell_size) << current_x
				<< "|" << std::setw(constants::cell_size) << current_y
				<< "|" << std::setw(constants::cell_size) << next_x
				<< "|" << std::setw(constants::cell_size) << next_y
				<< "|" << std::setw(constants::cell_size) << abs(next_x - current_x)
				<< "|" << std::setw(constants::cell_size) << abs(next_y - current_y)
				<< "|" << std::setw(constants::cell_size) << abs(f_1(current_x, current_y))
				<< "|" << std::setw(constants::cell_size) << abs(f_2(current_x, current_y))
				<< "|" << std::endl;

			if (
				(abs(next_x - current_x) <= e) &&
				(abs(next_y - current_y) <= e) &&
				(abs(sqrt(next_x) + next_y - 4) <= e) &&
				(abs(8 * sqrt(next_x) + pow(next_y, 2) - 20) <= e)
				)
			{
				std::cout << "Корни:\n";
				std::cout << "x = " << next_x << '\n';
				std::cout << "y = " << next_y << '\n';
				break;
			}

			k += 1;
			current_x = next_x;
			current_y = next_y;
		}
		std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
		for (int i{ 1 }; i < constants::count_of_columns; i++) {
			std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
		}
		std::cout << "+" << std::endl;
	}
	std::cout << "\nРешение модифицированным методом Ньютона." << std::endl;
	printFirstTableHeader();
	k = 0;
	current_x = x_0;
	current_y = y_0;
	if (x_0 == y_0) {
		std::cout << "\nИтерационный процесс модифицированного метода Ньютона окончен. Матрица Якоби является вырожденной!" << std::endl;
	}
	else {
		while (true)
		{
			if (current_x < 0) {
				std::cout << "\nИтерационный процесс окончен, так как x < 0." << std::endl;
				break;
			}

			if (current_y == 4) {
				std::cout << "\nИтерационный процесс окончен, так как y = 4." << std::endl;
				break;
			}

			next_x = current_x - ((2.f * y_0 * sqrt(x_0) / (y_0 - 4.f)) * (sqrt(current_x) + current_y - 4.f) + (-sqrt(x_0) / (y_0 - 4.f) * (8.f * sqrt(current_x) + current_y * current_y - 20.f)));

			next_y = current_y - ((-4.f / (y_0 - 4.f)) * (sqrt(current_x) + current_y - 4.f) + (1.f / (2.f * y_0 - 8.f)) * (8.f * sqrt(current_x) + current_y * current_y - 20.f));

			if (current_y == INFINITY || current_x == INFINITY || next_x == INFINITY || next_y == INFINITY
				|| abs(next_x - current_x) == INFINITY || abs(next_y - current_y) == INFINITY || abs(f_1(next_x, next_y)) == INFINITY || abs(f_2(next_x, next_y)) == INFINITY
				|| current_y == -INFINITY || current_x == -INFINITY || next_x == -INFINITY || next_y == -INFINITY
				|| abs(next_x - current_x) == -INFINITY || abs(next_y - current_y) == -INFINITY || abs(f_1(next_x, next_y)) == -INFINITY || abs(f_2(next_x, next_y)) == -INFINITY) {

				std::cout << "\nМодифицированный метод Ньютона расходится, т.к. обратная матрица Якоби не является непрерывной и мало меняющейся " <<
					"в области (окрестности), в которой ищем решение.\n";
				break;
			}

			if (std::isnan(current_y) || std::isnan(current_x) || std::isnan(next_x) || std::isnan(next_y)
				|| std::isnan(abs(next_x - current_x)) || std::isnan(abs(next_y - current_y)) || std::isnan(abs(f_1(next_x, next_y))) || std::isnan(abs(f_2(next_x, next_y))))
			{

				std::cout << "\nМодифицированный метод Ньютона расходится, т.к. обратная матрица Якоби не является непрерывной и мало меняющейся " <<
					"в области (окрестности), в которой ищем решение.\n";
				break;
			}

			std::cout << "|" << std::setw(constants::counter_cell_size) << k + 1
				<< "|" << std::setw(constants::cell_size) << current_x
				<< "|" << std::setw(constants::cell_size) << current_y
				<< "|" << std::setw(constants::cell_size) << next_x
				<< "|" << std::setw(constants::cell_size) << next_y
				<< "|" << std::setw(constants::cell_size) << abs(next_x - current_x)
				<< "|" << std::setw(constants::cell_size) << abs(next_y - current_y)
				<< "|" << std::setw(constants::cell_size) << abs(f_1(current_x, current_y))
				<< "|" << std::setw(constants::cell_size) << abs(f_2(current_x, current_y))
				<< "|" << std::endl;


			if (
				(abs(next_x - current_x) <= e) &&
				(abs(next_y - current_y) <= e) &&
				(abs(sqrt(next_x) + next_y - 4) <= e) &&
				(abs(8 * sqrt(next_x) + pow(next_y, 2) - 20) <= e)
				)
			{
				std::cout << "Корни:\n";
				std::cout << "x = " << next_x << '\n';
				std::cout << "y = " << next_y << '\n';
				break;
			}



			k += 1;
			current_x = next_x;
			current_y = next_y;
		}
	}
	std::cout << "+" << std::setw(constants::counter_cell_size) << std::string(constants::counter_cell_size, '-');
	for (int i{ 1 }; i < constants::count_of_columns; i++) {
		std::cout << "+" << std::setw(constants::cell_size) << std::string(constants::cell_size, '-');
	}
	std::cout << "+" << std::endl;
}

int main()
{
	std::setlocale(LC_ALL, "ru");
	while (true) {
		double x_0{};
		while (true) {
			std::cout << "Введите x_0: ";
			x_0 = getNumberFromConsole();
			if (x_0 < 0) std::cout << "x_0 должен быть положительным!!!" << std::endl;
			else break;
		}
		std::cout << "Введите y_0: ";
		double y_0{ getNumberFromConsole() };

		std::cout << "\nЗначение e = 10^(-3)" << std::endl;
		calculationByIterativeMethods(x_0, y_0, 0.001);

		std::cout << "\nЗначение e = 10^(-5)" << std::endl;
		calculationByIterativeMethods(x_0, y_0, 0.00001);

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


