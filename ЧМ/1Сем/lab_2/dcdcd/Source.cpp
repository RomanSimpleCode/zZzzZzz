#include <iostream>
#include <iomanip>

int main() {
	std::setlocale(LC_ALL, "ru");

	double x = 1;
	double e = pow(10, -5);
	std::cout.precision(6);

	double F = x - (1 / (pow(2, 1) * log(2) + 9)) * (pow(2, x) + 9 * x - 10);
	double alpha = 1 - (log(2) + 9) / (pow(2, 1) * log(2) + 9);
	double p = abs(x - F);
	double N = floor(log((e * (1 - alpha)) / p) / log(alpha) + 1);

	std::cout << "p(x_0, x_1) = " << p << "\nN_apr = " << N << std::endl;

	int i{ 0 };
	int w = 12;

	std::cout << std::setw(w) << "x" << " | " << std::setw(w) << "F" << " | " << std::setw(w) << "abs(x - F)" << " | " << std::setw(w) << "n+1" << " | " << std::setw(w) << "N" << std::endl;
	std::cout << std::setw(w) << x << " | " << std::setw(w) << F << " | " << std::setw(w) << abs(x - F) << " | " << std::setw(w) << i + 1 << " | " << std::setw(w) << N << std::endl;
	for (i = 1; (alpha / (1 - alpha) * abs(x - F) > e); i++) {
		x = F;
		F = x - (1 / (pow(2, 1) * log(2) + 9)) * (pow(2, x) + 9 * x - 10);

		std::cout << std::setw(w) << x << " | " << std::setw(w) << F << " | " << std::setw(w) << abs(x - F) << " | " << std::setw(w) << i + 1 << " | " << std::setw(w) << N << std::endl;
	}
	std::cout << "Решение x = " << F << "\nИтераций: " << i << "\n|x_n-x_(n-1)| = " << abs(x - F) << std::endl;
	return 1;
}
