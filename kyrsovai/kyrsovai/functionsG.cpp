#include "functionsG.h"

void printMatrix(float matrix[4][5]) {
	for (size_t i = 0; i < 4; i++) {
		for (size_t j = 0; j < 5; j++) {
			if (j == 4) std::cout << " | ";
			std::cout << std::setw(5) << matrix[i][j];
		}
		std::cout << std::endl;
	}

	std::cout << std::endl << std::endl;
	system("pause");
}

void addNewElemnets(float matrix[4][5]) {
	int new_element{ 0 };
	for (size_t i = 0; i < 4; i++) {                  // Добавление элементов для новой матрицы 
		for (size_t j = 0; j < 5; j++) {
			if (j != 4) {
				new_element = matrix_A[i][j];
			}
			else {
				new_element = matrix_b[i];
			}
			matrix[i][j] = new_element;
		}
	}

	std::cout << "Наша матрица выглядит следующим образом:" << std::endl; // Вывод получившейся матрицы
	printMatrix(matrix);
	std::cout << std::endl << std::endl;
}

void toRowEchelonForm(float matrix[4][5]) {
	int rows = 4, cols = 5;
	double epsilon = 1e-9; // Порог для обнуления малых значений

	for (int i = 0; i < rows; ++i) {
		// Находим ведущий элемент (pivot)
		double pivot = matrix[i][i];
		if (std::abs(pivot) < epsilon) {
			// Ищем строку с ненулевым элементом для обмена строк
			for (int k = i + 1; k < rows; ++k) {
				if (std::abs(matrix[k][i]) >= epsilon) {
					std::swap(matrix[i], matrix[k]);
					pivot = matrix[i][i];
					std::cout << "\nЭлементарное преобразование: обмен строк " << i + 1 << " и " << k + 1 << std::endl;
					printMatrix(matrix);
					break;
				}
			}
		}

		// Если ведущий элемент равен 0, продолжаем к следующей строке
		if (std::abs(pivot) < epsilon) continue;

		// Нормализуем строку (делим всю строку на ведущий элемент)
		std::cout << "\nЭлементарное преобразование: деление строки " << i + 1 << " на " << pivot << std::endl;
		for (int j = 0; j < cols; ++j) {
			matrix[i][j] /= pivot;
			// Убираем значения близкие к -0
			if (std::abs(matrix[i][j]) < epsilon) matrix[i][j] = 0;
		}
		printMatrix(matrix);

		// Обнуляем элементы под ведущим элементом
		for (int k = i + 1; k < rows; ++k) {
			double factor = matrix[k][i];
			if (std::abs(factor) < epsilon) continue; // Пропускаем, если множитель слишком мал

			std::cout << "\nЭлементарное преобразование: из строки " << k + 1
				<< " вычитается " << "строка " << i + 1 << " * " << factor << std::endl;
			for (int j = 0; j < cols; ++j) {
				matrix[k][j] -= factor * matrix[i][j];
				// Убираем значения близкие к -0
				if (std::abs(matrix[k][j]) < epsilon) matrix[k][j] = 0;
			}
			printMatrix(matrix);
		}
	}
	std::cout << "\nМатрица в ступенчатом виде:" << std::endl;
	printMatrix(matrix);
	std::cout << std::endl << std::endl;
}

void solveWithParameter(float matrix[4][5]) {
	float free_vals[4]{},    // Вектор для значений x1, x2, x3, x4 без параметра
		param_vals[4]{};   // Вектор для коэффициентов перед параметром x4

	// Поскольку последняя строка нулевая, x4 - это параметр.
	param_vals[3] = 1; // x4 = x4, поэтому коэффициент при параметре x4 для x4 равен 1
	free_vals[3] = 0;

	// Решаем систему уравнений начиная с третьей строки (в обратном порядке)
	for (int i = 2; i >= 0; --i) {
		double sum_free = matrix[i][4]; // Правая часть уравнения
		double sum_param = 0;

		// Учесть коэффициенты перед x3, x2, x1
		for (int j = i + 1; j < 4; ++j) {
			sum_free -= matrix[i][j] * free_vals[j];
			sum_param -= matrix[i][j] * param_vals[j];
		}

		// Сохраняем результаты
		free_vals[i] = sum_free / matrix[i][i];
		param_vals[i] = sum_param / matrix[i][i];
	}

	std::cout << "Таким образом мы получаем решение нашей системы:" << std::endl;
	for (size_t i = 0; i < 4; i++) {
		std::cout << "x" << i + 1 << " = ";
		if (free_vals[i] != 0) {
			std::cout << free_vals[i];
			if (param_vals[i] > 0) std::cout << " + ";
			else std::cout << " - ";
		}
		if (std::abs(param_vals[i]) != 1) std::cout << std::abs(param_vals[i]);
		std::cout << "y4" << std::endl;
	}

	std::cout << std::endl << std::endl;
	system("pause");
	return;
}


void method_Gauss() {
	float matrix[4][5]{}; // Новая матрица, которая будет подвержена элементарным преобразованиям

	addNewElemnets(matrix); // Заполняем матрицу элементами

	toRowEchelonForm(matrix); // Приводим к ступенчатому виду

	solveWithParameter(matrix); // Находим корни

	return;
}