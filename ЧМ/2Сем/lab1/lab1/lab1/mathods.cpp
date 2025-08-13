#include "methods.h"
#include "func.h"
#include <iomanip>
#include <iostream>
#include <vector>
#include <array>

void EulerMethodFunction(const double step, double& current_x, double& current_y) {
	double next_y = current_y + step * f(current_x, current_y);
	double next_x = current_x + step;

	current_x = next_x;
	current_y = next_y;
}

double K_1(const double step, const double current_x, const double current_y) {
	return step * f(current_x, current_y);
}

double K_2(const double K_1, const double step, const double current_x, const double current_y) {
	return step * f(current_x + 0.5 * step, current_y + 0.5 * K_1);
}

double K_3(const double K_2, const double step, const double current_x, const double current_y) {
	return step * f(current_x + 0.5 * step, current_y + 0.5 * K_2);
}

double K_4(const double K_3, const double step, const double current_x, const double current_y) {
	return step * f(current_x + step, current_y + K_3);
}

void RungeKuttaMethodFunction(const double step, double& current_x, double& current_y) {

	double k_1 = K_1(step, current_x, current_y);
	double k_2 = K_2(k_1, step, current_x, current_y);
	double k_3 = K_3(k_2, step, current_x, current_y);
	double k_4 = K_4(k_3, step, current_x, current_y);

	double next_y = current_y + 1.f / 6.f * (k_1 + 2.f * k_2 + 2.f * k_3 + k_4);
	double next_x = current_x + step;

	current_x = next_x;
	current_y = next_y;
}

double AdamsMethodFunction(const double step, const double& x_i, const double& x_i_1, const double& x_i_2, const double& x_i_3,
	const double& y_i, const double& y_i_1, const double& y_i_2, const double& y_i_3)
{
	return y_i + step / 24.f * (55 * f(x_i, y_i) - 59 * f(x_i_1, y_i_1) + 37 * f(x_i_2, y_i_2) - 9 * f(x_i_3, y_i_3));
}

void printTable(const int n, const double x_0, const double y_0, const double A, const double B) {
	double step = (B - A) / n;
	double current_x{};
	double current_y{};

	std::array<std::vector<double>, 5> res{};

	// Точное значение 
	current_x = x_0;
	current_y = y_0;
	res[1].push_back(current_y);
	res[0].push_back(current_x);
	for (int i{ 1 }; i <= n; i++) {
		current_x += step;
		current_y = y(current_x);


		res[1].push_back(current_y);
		res[0].push_back(current_x);
	}

	// Метод Эйлера
	current_x = x_0;
	current_y = y_0;
	res[2].push_back(current_y);
	for (int i{ 1 }; i <= n; i++) {
		EulerMethodFunction(step, current_x, current_y);
		res[2].push_back(current_y);
	}

	// Метод Рунге-Кутта
	current_x = x_0;
	current_y = y_0;
	res[3].push_back(current_y);
	for (int i{ 1 }; i <= n; i++) {

		RungeKuttaMethodFunction(step, current_x, current_y);

		res[3].push_back(current_y);
	}

	// Метод Адамса
	res[4].push_back(res[3][0]);
	res[4].push_back(res[3][1]);
	res[4].push_back(res[3][2]);
	res[4].push_back(res[3][3]);

	for (int i{ 3 }; i <= n; i++) {

		res[4].push_back(AdamsMethodFunction(step,
			res[0][i], res[0][i - 1], res[0][i - 2], res[0][i - 3],
			res[4][i], res[4][i - 1], res[4][i - 2], res[4][i - 3]));
	}


	// Выведение таблицы
	std::cout << "\n\n	n = " << n << std::endl;
	std::cout << std::string(175 + 9, '_') << std::endl;
	std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << "x_i" <<
		"|" << std::setw(15 + 5) << std::setprecision(10) << "y_i" <<
		"|" << std::setw(15 + 5) << std::setprecision(10) << "y_i_E" <<
		"|" << std::setw(15 + 5) << std::setprecision(10) << "|y_i_E - y_i|" <<
		"|" << std::setw(30 - 5) << std::setprecision(10) << "y_i_R_K" <<
		"|" << std::setw(30 - 5) << std::setprecision(10) << "|y_i_R_K - y_i|" <<
		"|" << std::setw(30 - 5) << std::setprecision(10) << "y_i_A" <<
		"|" << std::setw(30 - 5) << std::setprecision(10) << "|y_i_A - y_i|" <<
		"|" << std::endl;
	std::cout << std::string(175 + 9, '_') << std::endl;

	for (int i{}; i <= n; i++) {

		std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << res[0][i] <<
			"|" << std::setw(15 + 5) << std::setprecision(10) << res[1][i] <<
			"|" << std::setw(15 + 5) << std::setprecision(10) << res[2][i] <<
			"|" << std::setw(15 + 5) << std::setprecision(10) << abs(res[2][i] - res[1][i]) <<
			"|" << std::setw(30 - 5) << std::setprecision(10) << res[3][i] <<
			"|" << std::setw(30 - 5) << std::setprecision(10) << abs(res[1][i] - res[3][i]) <<
			"|" << std::setw(30 - 5) << std::setprecision(10) << res[4][i] <<
			"|" << std::setw(30 - 5) << std::setprecision(10) << abs(res[1][i] - res[4][i]) <<
			"|" << std::endl;
		std::cout << std::string(175 + 9, '_') << std::endl;
	}
}

void printSecondTable(const int n, const double x_0, const double y_0, const double A, const double B, double e) {
	double step = (B - A) / n;
	double current_x{};
	double current_y{};
	std::array<std::vector<double>, 6> res{};

	res[0].push_back(x_0);
	res[1].push_back(y_0);
	res[2].push_back(step);
	res[3].push_back(0);
	res[4].push_back(0);
	// Метод Рунге-Кутта
	current_x = x_0;
	current_y = y_0;
	while (!(fabs(current_x - B) <= 0.000001)) {
		double temp_x = current_x;
		double temp_y = current_y;
		double temp_y_2 = current_y;

		RungeKuttaMethodFunction(step, current_x, current_y);
		res[1].push_back(current_y);
		res[0].push_back(current_x);
		res[2].push_back(step);
		res[3].push_back(0);
		res[4].push_back(0);

		RungeKuttaMethodFunction(step, current_x, current_y);
		res[1].push_back(current_y);
		res[0].push_back(current_x);
		res[2].push_back(step);

		double y_h{ current_y };

		RungeKuttaMethodFunction(step * 2, temp_x, temp_y);

		double y_H{ temp_y };

		res[3].push_back(y_H);
		res[4].push_back(abs(y_H - y_h));
		if (!((fabs(y_H - y_h) - e) <= 0.0000001)) {
			current_x -= 2 * step;
			step /= 2;
			current_y = temp_y_2;
		}
		else {
			current_y = y_h;
		}
	}


	// Выведение таблицы
	std::cout << "\n\n	n = " << n << "   e = " << e << std::endl;
	std::cout << std::string(95 + 20*2 + 6 + 2, '_') << std::endl;
	std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << "x_i" <<
		"|" << std::setw(15 + 5) << std::setprecision(10) << "y_i" <<
		"|" << std::setw(15 + 5) << std::setprecision(10) << "y_i_R_K" <<
		"|" << std::setw(15 + 5) << std::setprecision(10) << "step" <<
		"|" << std::setw(15 + 5) << std::setprecision(10) << "|y_i - y_i_R_K|" <<
		"|" << std::setw(15 + 5) << std::setprecision(10) << "y_H" <<
		"|" << std::setw(15 + 5) << std::setprecision(10) << "|y_H - y_i_R_K|" <<
		"|" << std::endl;

	std::cout << std::string(95 + 20 * 2 + 6 + 2, '_') << std::endl;

	for (int i{}; i < res[0].size(); i++) {
		std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << res[0][i] <<
			"|" << std::setw(15 + 5) << std::setprecision(10) << y(res[0][i]) <<
			"|" << std::setw(15 + 5) << std::setprecision(10) << res[1][i] <<
			"|" << std::setw(15 + 5) << std::setprecision(10) << res[2][i] <<
			"|" << std::setw(15 + 5) << std::setprecision(10) << abs(y(res[0][i])-res[1][i]);

		if (res[3][i] == 0) {
			std::cout << "|" << std::setw(15 + 5) << std::setprecision(10) << "";
		}
		else {
			std::cout << "|" << std::setw(15 + 5) << std::setprecision(10) << res[3][i];
		}

		if (res[4][i] == 0) {
			std::cout << "|" << std::setw(15 + 5) << std::setprecision(10) << "" << "|" << std::endl;;
		}
		else {
			std::cout << "|" << std::setw(15 + 5) << std::setprecision(10) << res[4][i] << "|" << std::endl;;
		}
		std::cout << std::string(95 + 20 * 2 + 6 + 2, '_') << std::endl;
	}
}