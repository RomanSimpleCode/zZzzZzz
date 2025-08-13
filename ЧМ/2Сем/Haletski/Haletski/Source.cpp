#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Функция для умножения двух матриц
vector<vector<double>> multiplyMatrices(const vector<vector<double>>& A, const vector<vector<double>>& B) {
    int n = A.size();
    int m = B[0].size();
    int k = B.size();
    vector<vector<double>> result(n, vector<double>(m, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            for (int p = 0; p < k; ++p) {
                result[i][j] += A[i][p] * B[p][j];
            }
        }
    }
    return result;
}

// Функция для транспонирования матрицы
vector<vector<double>> transposeMatrix(const vector<vector<double>>& A) {
    int n = A.size();
    int m = A[0].size();
    vector<vector<double>> result(m, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            result[j][i] = A[i][j];
        }
    }
    return result;
}

// Функция для умножения матрицы на вектор
vector<double> multiplyMatrixVector(const vector<vector<double>>& A, const vector<double>& b) {
    int n = A.size();
    int m = A[0].size();
    vector<double> result(n, 0.0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            result[i] += A[i][j] * b[j];
        }
    }
    return result;
}

// Функция для разложения Холецкого
vector<vector<double>> choleskyDecomposition(const vector<vector<double>>& A) {
    int n = A.size();
    vector<vector<double>> L(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= i; ++j) {
            double sum = 0.0;
            for (int k = 0; k < j; ++k) {
                sum += L[i][k] * L[j][k];
            }
            if (i == j) {
                L[i][j] = sqrt(A[i][i] - sum);
            }
            else {
                L[i][j] = (A[i][j] - sum) / L[j][j];
            }
        }
    }
    return L;
}

// Прямой ход для нахождения y в Ly = b
vector<double> forwardSubstitution(const vector<vector<double>>& L, const vector<double>& b) {
    int n = L.size();
    vector<double> y(n, 0.0);
    for (int i = 0; i < n; ++i) {
        double sum = 0.0;
        for (int j = 0; j < i; ++j) {
            sum += L[i][j] * y[j];
        }
        y[i] = (b[i] - sum) / L[i][i];
    }
    return y;
}

// Обратный ход для нахождения x в L^T x = y
vector<double> backSubstitution(const vector<vector<double>>& LT, const vector<double>& y) {
    int n = LT.size();
    vector<double> x(n, 0.0);
    for (int i = n - 1; i >= 0; --i) {
        double sum = 0.0;
        for (int j = i + 1; j < n; ++j) {
            sum += LT[i][j] * x[j];
        }
        x[i] = (y[i] - sum) / LT[i][i];
    }
    return x;
}

int main() {
    setlocale(LC_ALL, "RU");

    // Исходная матрица A и вектор b
    vector<vector<double>> A = {
        {2, 1, 1, 1},
        {2, 0, 3, 3},
        {6, 4, -3, 0},
        {4, 5, 0, -3}
    };

    vector<double> b = { 1, 2, 0, 1 };

    // Преобразование матрицы в симметричную положительно определённую
    vector<vector<double>> AT = transposeMatrix(A);
    vector<vector<double>> A_sym = multiplyMatrices(AT, A);
    vector<double> b_sym = multiplyMatrixVector(AT, b);

    // Разложение Холецкого матрицы A_sym
    vector<vector<double>> L = choleskyDecomposition(A_sym);

    // Решение систем Ly = b_sym и L^T x = y
    vector<double> y = forwardSubstitution(L, b_sym);
    vector<double> x = backSubstitution(transposeMatrix(L), y);

    // Используем x4 как свободную переменную
    double x4 = 1.0; // пример значения свободной переменной

    // Выражаем остальные переменные через x4
    double x1 = x[0] + x4 * (1.0 / L[0][0]);
    double x2 = x[1] + x4 * (1.0 / L[1][1]);
    double x3 = x[2] + x4 * (1.0 / L[2][2]);

    // Вывод решения
    cout << "Общее решение системы: " << endl;
    cout << "x1 = " << x1 << " + " << (1.0 / L[0][0]) << " * x4" << endl;
    cout << "x2 = " << x2 << " + " << (1.0 / L[1][1]) << " * x4" << endl;
    cout << "x3 = " << x3 << " + " << (1.0 / L[2][2]) << " * x4" << endl;
    cout << "x4 = x4 (свободная переменная)" << endl;

    return 0;
}
