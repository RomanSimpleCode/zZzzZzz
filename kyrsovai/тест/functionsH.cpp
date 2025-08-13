#include "functionsH.h"

void printMatrixx(float matrix[4][4]) {
    for (size_t i = 0; i < 4; i++) {
        for (size_t j = 0; j < 4; j++) {
            std::cout << std::setw(5) << matrix[i][j];  // Выводим значение матрицы
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
    system("pause");  // Ожидание нажатия клавиши
}

void printMatrixB(float matrix_B[4][4]) {
    std::cout << "Матрица B:\n";
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (matrix_B[i][j] == -500) {
                std::cout << std::setw(10) << "b" + std::to_string(i) + std::to_string(j);
            }
            else {
                std::cout << std::setw(10) << matrix_B[i][j];
            }
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void printMatrixC(float matrix_C[4][4]) {
    std::cout << "Матрица C:\n";
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (matrix_C[i][j] == -500) {
                std::cout << std::setw(10) << "c" + std::to_string(i) + std::to_string(j);
            }
            else {
                std::cout << std::setw(10) << matrix_C[i][j];
            }
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}


void calculate_matrices(float matrix_B[4][4], float matrix_C[4][4]) {
    // Поэтапное вычисление матриц B и C
    for (int i = 0; i < 4; i++) {
        // Вычисление элементов матрицы B
        for (int j = 0; j < 4; j++) {
            if (matrix_B[i][j] == -500) {  // Считаем только для тех элементов, где -500
                if (j == 0) {
                    matrix_B[i][j] = matrix_A[i][j];  // bi1 = ai1
                }
                else {
                    float sum = 0;
                    for (int k = 0; k < j; k++) {
                        sum += matrix_B[i][k] * matrix_C[k][j];
                    }
                    matrix_B[i][j] = matrix_A[i][j] - sum;  // bij = aij - (сумма)
                }
            }
        }
        // Выводим матрицу B после каждой строки
        std::cout << "После вычисления строки " << i + 1 << " матрицы B:\n";
        printMatrixB(matrix_B);

        // Вычисление элементов матрицы C
        for (int j = i; j < 4; j++) {
            if (matrix_C[i][j] == -500) {  // Считаем только для тех элементов, где -500
                if (i == 0) {
                    matrix_C[i][j] = matrix_A[i][j] / matrix_B[i][i];  // c1j = a1j / b11
                }
                else {
                    float sum = 0;
                    for (int k = 0; k < i; k++) {
                        sum += matrix_B[i][k] * matrix_C[k][j];
                    }
                    matrix_C[i][j] = (matrix_A[i][j] - sum) / matrix_B[i][i];  // cij = (aij - (сумма)) / bii
                }
            }
        }
        // Выводим матрицу C после каждой строки
        std::cout << "После вычисления строки " << i + 1 << " матрицы C:\n";
        printMatrixC(matrix_C);
    }
}


void solve_by(float matrix_B[4][4], float matrix_C[4][4]) {
    float y[4]{};
    float x_1[4]{};
    float x_2[4]{};

    // Функция для решения уравнения By = b
    for (int i = 0; i < 4; i++) {  // Пропускаем последнюю строку (индекс 3)
        float sum = 0;
        for (int j = 0; j < i; j++) {
            sum += matrix_B[i][j] * y[j];
        }
        if (matrix_b[i] - sum == 0) y[i] = -500;
        else y[i] = (matrix_b[i] - sum) / matrix_B[i][i];
    }

    for (size_t i = 0; i < 4; i++) {
        if (y[i] == -500) std::cout << std::setw(5) << "y" << i + 1;
        else std::cout << std::setw(5) << y[i];
    }
    /*
    // Решение системы Cx = y
    for (int i = 0; i < 4; i++) {
        float sum = 0;
        for (int j = 0; j < i; j++) {
            sum += matrix_C[i][j] * (y[j] == -500 ? x_2[j] : x_1[j]);
        }
        if (y[i] == -500) {
            x_2[i] = (sum == 0) ? -500 : sum;  // коэффициент для x_2
        }
        else {
            x_1[i] = (matrix_C[i][i] != 0) ? (y[i] - sum) / matrix_C[i][i] : -500;  // для x_1
        }
    }

    // Вывод значений x_1 и x_2
    std::cout << "x_1: ";
    for (size_t i = 0; i < 4; i++) {
        if (y[i] == -500) {
            std::cout << std::setw(5) << "x" << i + 1;
        }
        else {
            std::cout << std::setw(5) << x_1[i];
        }
    }
    std::cout << std::endl;

    std::cout << "x_2: ";
    for (size_t i = 0; i < 4; i++) {
        if (y[i] == -500) {
            std::cout << std::setw(5) << "x" << i + 1;
        }
        else {
            std::cout << std::setw(5) << x_2[i];
        }
    }
    std::cout << std::endl;
    */

    system("pause");
}

void method_Khaletsky() {
    float matrix_B[4][4] = {
        { -500,    0,    0,    0},
        { -500, -500,    0,    0},
        { -500, -500, -500,    0},
        { -500, -500, -500, -500}
    };
    float matrix_C[4][4] = {
        { 1, -500, -500, -500},
        { 0,    1, -500, -500},
        { 0,    0,    1, -500},
        { 0,    0,    0,    1}
    };

    calculate_matrices(matrix_B, matrix_C);

    // Вывод результатов
    std::cout << "Матрица B:\n";
    printMatrixx(matrix_B);

    std::cout << "\nМатрица C:\n";
    printMatrixx(matrix_C);

    solve_by(matrix_B, matrix_C);

    return;
}