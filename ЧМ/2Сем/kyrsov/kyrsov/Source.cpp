#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

void printMatrix(const vector<vector<double>>& a, const vector<double>& b) {
    int n = a.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < a[i].size(); j++) {
            cout << setw(10) << a[i][j] << " ";
        }
        cout << " | " << setw(10) << b[i] << endl;
    }
    cout << endl;
}

void gaussianElimination(vector<vector<double>>& a, vector<double>& b) {
    int n = a.size();
    vector<double> x(n, 0);
    vector<bool> isFreeVariable(n, true);

    cout << "Метод Гаусса:" << endl;

    cout << "Начальная матрица:" << endl;
    printMatrix(a, b);

    for (int i = 0; i < n; i++) {
        // Поиск максимального элемента в столбце для текущей строки
        double maxElem = abs(a[i][i]);
        int maxRow = i;
        for (int k = i + 1; k < n; k++) {
            if (abs(a[k][i]) > maxElem) {
                maxElem = abs(a[k][i]);
                maxRow = k;
            }
        }

        // Перестановка строк
        if (maxRow != i) {
            swap(a[i], a[maxRow]);
            swap(b[i], b[maxRow]);
        }

        // Проверка на ноль в главном элементе
        if (abs(a[i][i]) < 1e-10) {
            continue;
        }

        // Исключение
        for (int k = i + 1; k < n; k++) {
            double t = a[k][i] / a[i][i];
            for (int j = i; j < n; j++) {
                a[k][j] -= t * a[i][j];
            }
            b[k] -= t * b[i];
        }

        cout << "Матрица после шага " << i + 1 << ":" << endl;
        printMatrix(a, b);
    }

    // Обратная подстановка
    for (int i = n - 1; i >= 0; i--) {
        double sum = b[i];
        for (int j = i + 1; j < n; j++) {
            sum -= a[i][j] * x[j];
        }

        if (abs(a[i][i]) > 1e-10) {
            x[i] = sum / a[i][i];
            isFreeVariable[i] = false;
        }
        else if (abs(sum) > 1e-10) {
            cout << "Система несовместна." << endl;
            return;
        }
    }

    // Вывод решения
    cout << "Решение:" << endl;
    for (int i = 0; i < n; i++) {
        if (isFreeVariable[i]) {
            cout << "x" << i + 1 << " = t" << endl;
        }
        else {
            cout << "x" << i + 1 << " = " << x[i];
            for (int j = 0; j < n; j++) {
                if (a[i][j] != 0 && isFreeVariable[j]) {
                    cout << " + (" << a[i][j] << " * t)";
                }
            }
            cout << endl;
        }
    }
}

int main() {
    setlocale(LC_ALL, "RU");

    // Определение системы уравнений
    vector<vector<double>> A = {
        {2, 1, 1, 1},
        {2, 0, 3, 3},
        {6, 4, -3, 0},
        {4, 5, 0, -3}
    };
    vector<double> b = { 1, 2, 0, 1 };

    // Решение системы методом Гаусса
    gaussianElimination(A, b);

    return 0;
}
