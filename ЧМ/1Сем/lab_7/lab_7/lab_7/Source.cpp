#include <iostream>
#include "myfuncs.h"
#include "constants.h"
#include <iomanip>

//Вычисление шага h
long double get_step_h(const int& n)
{
	return ((A - a) / (2 * n));
}

//Вычисление шага k
long double get_step_k(const int& m)
{
	return ((B - b) / (2 * m));
}

//Вычисление значения f(x,y)
long double get_f(const long double& x, const long double& y)
{
	if (-sqrt(2) <= x && x <= sqrt(2) && pow(x, 2) <= y && y <= 2)
		return pow(x, 2) + y;
	else
		return 0;
}

//Вычисление x_i
long double get_xi(const int& i, const int& n)
{
	return (x_0 + i * get_step_h(n));
}

//Вычисление y_j
long double get_yj(const int& j, const int& m)
{
	return (y_0 + j * get_step_k(m));
}

//Построение матрицы lambda
std::vector<std::vector<int>> get_lambda_matrix(const std::size_t& n, const std::size_t& m)
{
	std::vector<std::vector<int>> matrix(2 * m + 1, std::vector<int>(2 * n + 1, 0));

	//Угловые элементы матрицы.
	matrix[0][0] = 1;
	matrix[2 * m][2 * n] = 1;
	matrix[2 * m][0] = 1;
	matrix[0][2 * n] = 1;

	//Элементы первого и последнего столбца матрицы.
	for (int j{ 1 }; j < 2 * m; j++)
	{
		if (((j - 1) % 2) == 1)
		{
			matrix[j][0] = 2;
			matrix[j][2 * n] = 2;
		}
		else
		{
			matrix[j][0] = 4;
			matrix[j][2 * n] = 4;
		}
	}

	//Элементы первой и последней строки матрицы.
	for (int i{ 1 }; i < 2 * n; ++i)
	{
		if (((i - 1) % 2) == 1)
		{
			matrix[0][i] = 2;
			matrix[2 * m][i] = 2;
		}
		else
		{
			matrix[0][i] = 4;
			matrix[2 * m][i] = 4;
		}
	}

	//Все остальные элементы.
	for (int i{ 1 }; i < 2 * m; ++i)
	{
		for (int j{ 1 }; j < 2 * n; ++j)
		{
			matrix[i][j] = matrix[0][j] * matrix[i][0];
		}
	}

	for (int i{}; i < 2 * m + 1; i++)
    {
        for (int j{}; j < 2 * n + 1; j++)
        {
            std::cout << matrix[i][j] << "\t";
        }
        std::cout << std::endl;
    }

    std::cout << "\n\n\n\n";

	return matrix;
}

//Точное решение двойного интеграла.
long double get_exact_value(const long double& x)
{
	return 2. * pow(x, 3) / 3 + 2. * x - 3. * pow(x, 5) / 10;
}

//Вычисление решения двойного интеграла по куботурной формуле Симпсона.
void simpsonFormula(const int& n, const int& m)
{
	std::vector<std::vector<int>> lambdaMatrix{ get_lambda_matrix(n, m) };
	long double result{};
	long double h{ get_step_h(n) }, k{ get_step_k(m) };

	for (int j{}; j <= 2 * m; j++)
	{
		for (int i{}; i <= 2 * n; i++)
		{
			long double xi{ get_xi(i, n) };
			long double yj{ get_yj(j, m) };
			result += lambdaMatrix[j][i] * get_f(xi, yj);
		}
	}
	result *= h * k / 9;

	long double I{ get_exact_value(A) - get_exact_value(a) };
	//Заполнение таблицы.
	std::cout << "|" << std::setw(10) << std::setprecision(10) << 2 * n <<
		"|" << std::setw(10) << std::setprecision(10) << 2 * m <<
		"|" << std::setw(15) << std::setprecision(10) << I <<
		"|" << std::setw(15) << std::setprecision(10) << result <<
		"|" << std::setw(30) << std::setprecision(11) << abs(I - result) <<
		"|" << std::endl;
	std::cout << std::string(86, '_') << std::endl;
}


int main()
{
	setlocale(LC_ALL, "ru");
	int n_values[3]{}, m_values[3]{};
	bool cycle{ true };
	while (cycle)
	{
		//Получение значений n и m (3 варианта пар).
		for (int i{}; i < 3; i++)
		{
			n_values[i] = get_n_m_values('n', i);
			m_values[i] = get_n_m_values('m', i);
			std::cout << std::endl;
		}
		//Вывод таблицы.
		printTable();
		for (int i{}; i < 3; i++)
			simpsonFormula(n_values[i], m_values[i]);

	}
	return 0;
}