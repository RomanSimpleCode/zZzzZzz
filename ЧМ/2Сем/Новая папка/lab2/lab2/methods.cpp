#include "funcs.h"
#include <array>
#include <vector>
#include <iomanip>
#include <iostream>

namespace cnst {
	const double alpha_0{ 1 };
	const double alpha_1{ 1 };
	const double beta_0{ -2 };
	const double beta_1{ 4 };

	const double a{ 0 };
	const double A{ 1 };
	const double b{ 1 };
	const double B{ 1.7 };
}

double m_i(const double x, const double h) {
	return (2 * pow(h, 2) * q(x) - 4) / (2 + h * p(x));
}

double r_i(const double x, const double h) {
	return (2 - h * p(x)) / (2 + h * p(x));
}

double fi_i(const double x, const double h) {
	return (2 * pow(h, 2) * f(x)) / (2 + h * p(x));
}

double c_0(const double h) {
	return cnst::alpha_0 / (h * cnst::alpha_1 - cnst::alpha_0);
}

double d_0(const double h) {
	return (cnst::A * h) / cnst::alpha_0;
}

double c_i(const double m_i, const double r_i, const double c_i_1) {
	return 1 / (m_i - r_i * c_i_1);
}

double d_i(const double fi_i, const double r_i, const double c_i_1, const double d_i_1) {
	return (fi_i - r_i * c_i_1 * d_i_1);
}

double y_n(const double h, const double c_n_1, const double d_n_1) {
	return (cnst::B * h + cnst::beta_0 * c_n_1 * d_n_1) / (cnst::beta_0 * (1 + c_n_1) + h * cnst::beta_1);
}

double y_i(const double c_i, const double d_i, const double y_i_1) {
	return (c_i * (d_i - y_i_1));
}

double y_0(double A, double h, double y_1, double alpha_0, double alpha_1) {
	return (A * h - alpha_0 * y_1) / (alpha_1 * h - alpha_0);
} 

//double y_0()

void res(int n) {
	std::array<std::vector<double>, 8> table;
	double step{ (cnst::b - cnst::a) / n };
	double current_x{ cnst::a };
	table[0].push_back(0);
	table[1].push_back(current_x);
	table[2].push_back(0);
	table[3].push_back(m_i(current_x, step));
	table[4].push_back(r_i(current_x, step));
	table[5].push_back(fi_i(current_x, step));
	table[6].push_back(c_0(step));
	table[7].push_back(d_0(step));

	for (int i{ 1 }; abs(current_x - cnst::b) >= 0.0000000001; i++) {
		current_x += step;
		table[0].push_back(i);
		table[1].push_back(current_x);
		table[2].push_back(0);
		table[3].push_back(m_i(current_x, step));
		table[4].push_back(r_i(current_x, step));
		table[5].push_back(fi_i(current_x, step));

		if (i != 0) {
			table[6].push_back(c_i(table[3][i], table[4][i], table[6][i - 1]));
		}
		else {
			table[6].push_back(c_0(step));
		}
		if (i != 0) {
			table[7].push_back(d_i(table[5][i], table[4][i], table[6][i - 1], table[7][i - 1]));
		}
		else {
			table[7].push_back(d_0(step));
		}
	}

	table[2][n] = (y_n(step, table[6][n - 1], table[7][n - 1]));

	for (int i{ n - 1 }; abs(current_x - cnst::a) >= 0.0000000001; i--) {
		current_x -= step;
		table[2][i] = (y_i(table[6][i], table[7][i], table[2][i + 1]));
	}

	std::cout << std::string(175 + 9 - 35 - 5, '_') << std::endl;
	std::cout << "|" << std::setw(10) << std::setprecision(10) << "i" <<
		"|" << std::setw(15) << std::setprecision(10) << "x_i" <<
		"|" << std::setw(15) << std::setprecision(10) << "y_i" <<
		"|" << std::setw(15) << std::setprecision(10) << "m_i" <<
		"|" << std::setw(30 - 10) << std::setprecision(10) << "r_i" <<
		"|" << std::setw(30 - 10) << std::setprecision(10) << "fi_i" <<
		"|" << std::setw(30 - 10) << std::setprecision(10) << "c_i" <<
		"|" << std::setw(30 - 10) << std::setprecision(10) << "d_i" <<
		"|" << std::endl;
	std::cout << std::string(175 + 9 - 35 - 5, '_') << std::endl;

	for (int i{}; i <= n; i++) {

		std::cout << "|" << std::setw(10) << std::setprecision(10) << table[0][i] <<
			"|" << std::setw(15) << std::setprecision(10) << table[1][i] <<
			"|" << std::setw(15) << std::setprecision(10) << table[2][i];
		if (i == n) {
			std::cout << "|" << std::setw(15) << std::setprecision(10) << " " <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << " " <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << " " <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << " " <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << " " <<
				"|" << std::endl;
		}
		else if (i == 0) {
			std::cout << "|" << std::setw(15) << std::setprecision(10) << " " <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << " " <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << " " <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << table[6][i] <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << table[7][i] <<
				"|" << std::endl;
		}
		else {
			std::cout << "|" << std::setw(15) << std::setprecision(10) << table[3][i] <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << table[4][i] <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << table[5][i] <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << table[6][i] <<
				"|" << std::setw(30 - 10) << std::setprecision(10) << table[7][i] <<
				"|" << std::endl;
		}
		std::cout << std::string(175 + 9 - 35 - 5, '_') << std::endl;
	}

	std::cout << "y_0 = " << y_0(cnst::A, step, table[2][1], cnst::alpha_0, cnst::alpha_1) << "  table[2][0] = " << table[2][0] << "  abs(y_0 - table[2][0]) = " << std::fixed << std::setprecision(10) << abs(table[2][0] - y_0(cnst::A, step, table[2][1], cnst::alpha_0, cnst::alpha_1)) << "\n\n\n";
	std::cout.unsetf(std::ios::fixed);
}

