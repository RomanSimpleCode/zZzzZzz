import numpy
import matplotlib.pyplot as plt
from prettytable import PrettyTable

def create_normal_equations(x, y, degree=6):    
    # Составление матрицы A и вектора B
    A = numpy.zeros((degree + 1, degree + 1))
    B = numpy.zeros(degree + 1)
    
    for i in range(degree + 1):
        for j in range(degree + 1):
            A[i][j] = numpy.sum(x**(i + j))  # Сумма x^(i+j)
        B[i] = numpy.sum(y * (x**i))  # Сумма y * x^i

    return A, B

def gauss(A, B):
    n = len(A)
    
    # Прямой ход (приводим к верхней треугольной матрице)
    for i in range(n):
        # Находим строку с максимальным элементом для стабильности
        max_row = max(range(i, n), key=lambda r: abs(A[r][i]))
        A[i], A[max_row] = A[max_row], A[i]
        B[i], B[max_row] = B[max_row], B[i]
        
        # Приводим элементы ниже главной диагонали к нулю
        for j in range(i + 1, n):
            ratio = A[j][i] / A[i][i]
            for k in range(i, n):
                A[j][k] -= ratio * A[i][k]
            B[j] -= ratio * B[i]
    
    # Обратный ход (вычисляем переменные)
    X = [0] * n
    for i in range(n - 1, -1, -1):
        X[i] = B[i] / A[i][i]
        for j in range(i - 1, -1, -1):
            B[j] -= A[j][i] * X[i]

    return X    

def polynomial_regression(table, degree):
    # Создание матрицы Вандермонда для полинома
    x_vals = numpy.array([row['x'] for row in table])
    y_vals = numpy.array([row['y'] for row in table])

    # Строим матрицу для полиномиальной регрессии
    A, B = create_normal_equations(x_vals, y_vals, degree)
    rX = gauss(A, B)
    return rX

def return_parabolic_coefficients(table):
    n = len(table)
    sum_x = sum(row['x'] for row in table)
    sum_x_2 = sum(row['x^2'] for row in table)
    sum_x_3 = sum(row['x']**3 for row in table)
    sum_x_4 = sum(row['x']**4 for row in table)
    sum_y = sum(row['y'] for row in table)
    sum_xy = sum(row['x'] * row['y'] for row in table)
    sum_xy_2 = sum(row['x^2'] * row['y'] for row in table)
    
    a = numpy.array([[n, sum_x, sum_x_2],
                     [sum_x, sum_x_2, sum_x_3],
                     [sum_x_2, sum_x_3, sum_x_4]])
    b = numpy.array([sum_y, sum_xy, sum_xy_2])

    a0, a1, a2 = gauss(a, b)

    res = {
        "a0": a0,
        "a1": a1,
        "a2": a2
    }
    return res
    

def read_and_create_table(x_filename, y_filename):
    def read_file_to_list(filename):
        with open(filename, 'r') as file:
            return [float(line.strip()) for line in file]

    x_values = read_file_to_list(x_filename)
    y_values = read_file_to_list(y_filename)

    if len(x_values) != len(y_values):
        raise ValueError("Размеры массивов x и y не совпадают!")

    table = []
    for x, y in zip(x_values, y_values):
        row = {
            "x": x,
            "y": y,
            "x^2": x ** 2,
            "y^2": y ** 2,
            "xy": x * y
        }
        table.append(row)

    table = sorted(table, key=lambda row: row['x'])
    
    return table

table = read_and_create_table('x_file.txt', 'y_file.txt')

def return_linear_coefficients(table):
    n = len(table)
    sum_x_2 = sum(row['x^2'] for row in table)
    sum_y_2 = sum(row['y^2'] for row in table)
    sum_x = sum(row['x'] for row in table)
    sum_y = sum(row['y'] for row in table)
    sum_xy = sum(row['xy'] for row in table)
    A = n * sum_x_2 - numpy.pow(sum_x, 2)
    A0 = sum_y * sum_x_2 - sum_x * sum_xy
    A1 = n * sum_xy - sum_x * sum_y
    B = n * sum_y_2 - numpy.pow(sum_y, 2)
    B0 = sum_x * sum_y_2 - sum_y * sum_xy
    B1 = A1
    S_2_y = 1 / (n - 1) * (sum_y_2 - 1 / n * numpy.pow(sum_y, 2))
    S_2_x = 1 / (n - 1) * (sum_x_2 - 1 / n * numpy.pow(sum_x, 2))
    S_y__ = numpy.sqrt(S_2_y / n) 
    S_x__ = numpy.sqrt(S_2_x / n)
    res = {
            "a0": A0 / A,
            "a1": A1 / A,
            "b0": B0 / B,
            "b1": B1 / B,
            "r" : A1 / numpy.sqrt(A * B),
            "S_2_x": S_2_x,
            "S_2_y": S_2_y,
            "S_x__": S_x__,
            "S_y__": S_y__
    }
    return res


def return_hyperbolic_coefficients(table):
    h_table = [{
            "z": 1 / row["x"],
            "y": row["y"],
            "z^2": numpy.pow((1 / row["x"]), 2),
            "y^2": row["y^2"],
            "zy": (1 / row["x"]) * row["y"]
            } for row in table]
    
    n = len(h_table)
    sum_zy = sum(row["zy"] for row in h_table)
    sum_y = sum(row["y"] for row in h_table)
    sum_z = sum(row["z"] for row in h_table)
    sum_z_2 = sum(row["z^2"] for row in h_table)
    a1 = (n*sum_zy - sum_y*sum_z) / (n * sum_z_2 - numpy.pow(sum_z,2))
    a0 = 1/n * (sum_y - a1*sum_z)
    res = {
        "a1": a1,
        "a0": a0
    }
    return res

def return_exponential_coefficients(table):
    n =  len(table)
    sum_ln_y_x = sum(numpy.log(row["y"]) * row["x"] for row in table)
    sum_ln_y = sum(numpy.log(row["y"]) for row in table)
    sum_x = sum(row["x"] for row in table)
    sum_x_2 = sum(numpy.pow(row["x"], 2) for row in table)
    b1 = ((n * sum_ln_y_x) - sum_ln_y * sum_x ) / (n * sum_x_2 - numpy.pow(sum_x, 2))
    b0 = 1 / n * (sum_ln_y - b1 * sum_x)
    res = {
        "a1": b1,
        "a0": numpy.exp(b0)
    }
    return res

def return_power_regression_coefficients(table):
    n = len(table)
    sum_ln_x = sum(numpy.log(row["x"]) for row in table)
    sum_ln_y = sum(numpy.log(row["y"]) for row in table)
    sum_ln_x_squared = sum(numpy.log(row["x"])**2 for row in table)
    sum_ln_y_ln_x = sum(numpy.log(row["y"]) * numpy.log(row["x"]) for row in table)

    b1 = (n * sum_ln_y_ln_x - sum_ln_y * sum_ln_x) / (n * sum_ln_x_squared - sum_ln_x ** 2)
    b0 = 1 / n * (sum_ln_y - b1 * sum_ln_x)
    a0 = numpy.exp(b0)
    a1 = b1

    y_mean = sum(row["y"] for row in table) / n
    ln_y_pred = [b0 + b1 * numpy.log(row["x"]) for row in table]
    numerator = sum((pred - numpy.log(y_mean)) ** 2 for pred in ln_y_pred)
    denominator = sum((numpy.log(row["y"]) - numpy.log(y_mean)) ** 2 for row in table)
    R_squared = numerator / denominator

    return {
        "a0": a0,
        "a1": a1,
        "R_squared": R_squared,
        "ln_y_pred": ln_y_pred
    }

def return_logarithmic_regression_coefficients(table):
    n = len(table)
    sum_ln_x = sum(numpy.log(row["x"]) for row in table)
    sum_y = sum(row["y"] for row in table)
    sum_ln_x_y = sum(numpy.log(row["x"]) * row["y"] for row in table)
    sum_ln_x_squared = sum(numpy.log(row["x"])**2 for row in table)

    a1 = (n * sum_ln_x_y - sum_ln_x * sum_y) / (n * sum_ln_x_squared - sum_ln_x ** 2)
    a0 = 1 / n * (sum_y - a1 * sum_ln_x)

    y_mean = sum(row["y"] for row in table) / n
    y_pred = [a0 + a1 * numpy.log(row["x"]) for row in table]
    numerator = sum((pred - y_mean) ** 2 for pred in y_pred)
    denominator = sum((row["y"] - y_mean) ** 2 for row in table)
    R_squared = numerator / denominator

    return {
        "a0": a0,
        "a1": a1,
        "R_squared": R_squared,
        "y_pred": y_pred
    }
    
# Получение коэффициентов линейной регрессии
linear_coefs = return_linear_coefficients(table)

# Создание данных для линейной регрессии
linear_table = [
    [row["x"] for row in table],
    [(linear_coefs["a0"] + linear_coefs["a1"] * row["x"]) for row in table]
]

# Получение коэффициентов гиперболической регрессии
hyperbolic_coefs = return_hyperbolic_coefficients(table)

# Создание данных для гиперболической регрессии
hyperbolic_table = [
    [row["x"] for row in table],
    [(hyperbolic_coefs["a0"] + hyperbolic_coefs["a1"] / row["x"]) for row in table]
]

# Получение коэффициентов экспоненциальной регрессии
exp_coefs = return_exponential_coefficients(table)

# Создание данных для экспоненциальной регрессии
exponential_table = [
    [row["x"] for row in table],
    [(exp_coefs["a0"] * numpy.exp(exp_coefs["a1"] * row["x"])) for row in table]
]

# Степень полинома
degree = 6

# Получаем коэффициенты полиномиальной регрессии
polynomial_coefs = polynomial_regression(table, degree)

# Создание данных для полиномиальной регрессии
polynomial_table = [
    [row["x"] for row in table],
    [sum(polynomial_coefs[i] * row["x"]**(i) for i in range(degree + 1)) for row in table]
]


# Лог
log_coefs = return_logarithmic_regression_coefficients(table)
log_table = [
    [row["x"] for row in table],
    log_coefs["y_pred"]
]

# Степ
power_coefs = return_power_regression_coefficients(table)
power_table = [
    [row["x"] for row in table],
    [numpy.exp(pred) for pred in power_coefs["ln_y_pred"]]
]

# Данные для графика
x_table = [row["x"] for row in table]
y_table = [row["y"] for row in table]

# Визуализация данных
plt.scatter(x_table, y_table, color='blue', label='Экспериментальные точки')
plt.plot(linear_table[0], linear_table[1], color='red', label='Линейная регрессия')
plt.plot(exponential_table[0], exponential_table[1], color='black', label='Экспоненциальная регрессия')

plt.plot(polynomial_table[0], polynomial_table[1], color='brown', label=f'Полиномиальная регрессия (степень {degree})')
plt.plot(power_table[0], power_table[1], color='cyan', label=f'Степенная регрессия')
plt.plot(log_table[0], log_table[1], color='pink', label=f'Логарифмическая регрессия')

# Таблица 1: Исходные данные и расчетные значения
table1 = PrettyTable()
table1.field_names = ["№", "x", "y", "x^2", "y^2", "xy"]

# Заполняем таблицу данными
for idx, row in enumerate(table, start=1):
    table1.add_row([idx, row["x"], row["y"], row["x^2"], row["y^2"], row["xy"]])

# Добавление строк с суммами и средними значениями
sum_x = sum(row["x"] for row in table)
sum_y = sum(row["y"] for row in table)
sum_x2 = sum(row["x^2"] for row in table)
sum_y2 = sum(row["y^2"] for row in table)
sum_xy = sum(row["xy"] for row in table)
avg_x = sum_x / len(table)
avg_y = sum_y / len(table)
avg_x2 = sum_x2 / len(table)
avg_y2 = sum_y2 / len(table)
avg_xy = sum_xy / len(table)

# Добавляем строку с суммами
table1.add_row(["Суммы", sum_x, sum_y, sum_x2, sum_y2, sum_xy])
# Добавляем строку со средними значениями
table1.add_row(["Средние", avg_x, avg_y, "", "", ""])

# Запись таблицы 1 в файл
with open("table1.txt", "w", encoding="utf-8") as file:
    file.write(str(table1))

# Запись коэффициентов в файл
with open("table1.txt", "a", encoding="utf-8") as file:
    file.write("\nКоэффициенты линейной регрессии:\n")
    file.write(f"a0 = {linear_coefs['a0']}\n")
    file.write(f"a1 = {linear_coefs['a1']}\n")
    file.write(f"b0 = {linear_coefs['b0']}\n")
    file.write(f"b1 = {linear_coefs['b1']}\n")
    file.write(f"r = {linear_coefs['r']}\n")
    file.write(f"S_2_y = {linear_coefs['S_2_y']}\n")
    file.write(f"S_2_x = {linear_coefs['S_2_x']}\n")
    file.write(f"S_y__ = {linear_coefs['S_y__']}\n")
    file.write(f"S_x__ = {linear_coefs['S_x__']}\n")
    

# Таблица 2: Линейная регрессия
table2 = PrettyTable()
table2.field_names = ["№", "x линейной регрессии", "y линейной регрессии"]
yp_diff_squared_l = 0
y_diff_squared_l = 0
for idx, (x, y, row)  in enumerate(zip(linear_table[0], linear_table[1], table), start=1):
    table2.add_row([idx, x, y])
    yp_diff_squared_l += numpy.pow(y - avg_y, 2)
    y_diff_squared_l  += numpy.pow(row["y"] - avg_y, 2)
    
with open("table1.txt", "a", encoding="utf-8") as file:
    file.write(str(table2))

with open("table1.txt", "a", encoding="utf-8") as file:
    file.write(f"\nR^2 = {yp_diff_squared_l / y_diff_squared_l }\n")

# Таблица 5: Экспоненциальная регрессия
table5 = PrettyTable()
table5.field_names = ["№", "x", "y", "ln(y)", "ln(y)*x", "ln(y_p)", "(ln(y) - ln(y_средний))^2_1", "(ln(y) - ln(y_средний))^2_2"]

ln_y_mean = numpy.log(avg_y)
sum_ln_y = 0
sum_ln_yx = 0
sum_ln_yp_diff_squared_1 = 0
sum_y_diff_squared_2 = 0

# Добавляем строки в таблицу и вычисляем суммы
for idx, (row, y_p) in enumerate(zip(table, exponential_table[1]), start=1):
    ln_y = numpy.log(row["y"])
    ln_yx = ln_y * row["x"]
    ln_yp = numpy.log(y_p)
    ln_yp_diff_squared_1 = (ln_yp - ln_y_mean) ** 2
    y_diff_squared_2 = (ln_y - ln_y_mean) ** 2
    
    table5.add_row([idx, row["x"], row["y"], ln_y, ln_yx, ln_yp, ln_yp_diff_squared_1, y_diff_squared_2])
    
    # Суммируем значения
    sum_ln_y += ln_y
    sum_ln_yx += ln_yx
    sum_ln_yp_diff_squared_1 += ln_yp_diff_squared_1
    sum_y_diff_squared_2 += y_diff_squared_2

# Вычисляем средние значения
n = len(table)  # количество строк в таблице
avg_ln_y = sum_ln_y / n
avg_ln_yx = sum_ln_yx / n
avg_ln_yp_diff_squared_1 = sum_ln_yp_diff_squared_1 / n
avg_y_diff_squared_2 = sum_y_diff_squared_2 / n

# Добавляем строки с суммами и средними значениями
table5.add_row(["Суммы", sum_x, sum_y, sum_ln_y, sum_ln_yx, "", sum_ln_yp_diff_squared_1, sum_y_diff_squared_2])
table5.add_row(["Средние", "", "", avg_ln_y, avg_ln_yx, "", avg_ln_yp_diff_squared_1, avg_y_diff_squared_2])

# Запись таблицы 5 в файл
with open("table5.txt", "w", encoding="utf-8") as file:
    file.write(str(table5))

# Запись коэффициентов экспоненциальной регрессии в файл
with open("table5.txt", "a", encoding="utf-8") as file:
    file.write("\nКоэффициенты экспоненциальной регрессии:\n")
    file.write(f"a0 = {exp_coefs['a0']}\n")
    file.write(f"a1 = {exp_coefs['a1']}\n")
    file.write(f"R^2 = {sum_ln_yp_diff_squared_1 / sum_y_diff_squared_2}\n")

# Таблица для полиномиальной регрессии
table_polynomial = PrettyTable()
table_polynomial.field_names = ["№", "x", "y", "y_p (полиномиальная регрессия)", "(y_p - y_средний)^2", "(y - y_средний)^2"]

# Суммируем значения для (y_p - y_средний)^2 и (y - y_средний)^2
sum_yp_diff_squared = 0
sum_y_diff_squared = 0

for idx, (row, y_p) in enumerate(zip(table, polynomial_table[1]), start=1):
    y_mean = avg_y
    yp_diff_squared = (y_p - y_mean) ** 2
    y_diff_squared = (row["y"] - y_mean) ** 2
    
    # Добавляем строки в таблицу
    table_polynomial.add_row([idx, row["x"], row["y"], y_p, yp_diff_squared, y_diff_squared])
    
    # Добавляем к суммам
    sum_yp_diff_squared += yp_diff_squared
    sum_y_diff_squared += y_diff_squared

# Добавление суммы для столбцов
table_polynomial.add_row(["Суммы", "", sum_y, "", sum_yp_diff_squared, sum_y_diff_squared])

# Запись таблицы полиномиальной регрессии в файл
with open("table_polynomial.txt", "w", encoding="utf-8") as file:
    file.write(str(table_polynomial))

# Запись коэффициентов полиномиальной регрессии в файл
with open("table_polynomial.txt", "a", encoding="utf-8") as file:
    file.write("\nКоэффициенты полиномиальной регрессии (степень 2):\n")
    for i, coef in enumerate(polynomial_coefs):
        file.write(f"a{i} = {coef}\n")
    
    # Рассчитываем R^2
    r2 = sum_yp_diff_squared / sum_y_diff_squared
    file.write(f"R^2 = {r2}\n")
    file.write(f"\nПри Cr_воды = 0,034 Cr_волосы = {polynomial_coefs[0] * 0.034 ** 0 + polynomial_coefs[1] * 0.034 ** 1 + polynomial_coefs[2] * 0.034 ** 2 + polynomial_coefs[3] * 0.034 ** 3 + polynomial_coefs[4] * 0.034 ** 4 + polynomial_coefs[5] * 0.034 ** 5 + polynomial_coefs[6] * 0.034 ** 6}\n")

    

# Запись таблицы для логарифмической регрессии
log_table_file = PrettyTable()
log_table_file.field_names = ["№", "x", "y", "log(x)", "log(x) * y", "y_pred", "(y_pred - y_mean)^2", "(y - y_mean)^2"]
log_y_mean = numpy.mean([row["y"] for row in table])
log_num = 0
log_denom = 0

for idx, row in enumerate(table, start=1):
    log_x = numpy.log(row["x"])
    log_x_y = log_x * row["y"]
    y_pred = log_coefs["y_pred"][idx - 1]
    num = (y_pred - log_y_mean) ** 2
    denom = (row["y"] - log_y_mean) ** 2
    log_num += num
    log_denom += denom
    log_table_file.add_row([idx, row["x"], row["y"], log_x, log_x_y, y_pred, num, denom])

log_table_file.add_row(["Суммы", "", sum(row["y"] for row in table), "", "", "", log_num, log_denom])
log_table_file.add_row(["Средние", "", log_y_mean, "", "", "", log_num / len(table), log_denom / len(table)])

with open("table_log.txt", "a", encoding="utf-8") as file:
    file.write("\nLogarithmic Regression:\n")
    file.write(str(log_table_file))
    file.write(f"\nКоэффициенты логарифмической регрессии:\n")
    file.write(f"a0 = {log_coefs['a0']}\n")
    file.write(f"a1 = {log_coefs['a1']}\n")
    file.write(f"R^2 = {log_coefs['R_squared']}\n")

# Запись таблицы для степенной регрессии
power_table_file = PrettyTable()
power_table_file.field_names = ["№", "x", "y", "log(x)", "log(y)", "log(x)^2", "log(y) * log(x)", "log(y_pred)", "(log(y_pred) - log(y_mean))^2", "(log(y) - log(y_mean))^2"]
power_y_mean = numpy.mean([numpy.log(row["y"]) for row in table])
power_num = 0
power_denom = 0

for idx, row in enumerate(table, start=1):
    log_x = numpy.log(row["x"])
    log_y = numpy.log(row["y"])
    log_x_sq = log_x ** 2
    log_y_log_x = log_y * log_x
    log_y_pred = power_coefs["ln_y_pred"][idx - 1]
    num = (log_y_pred - power_y_mean) ** 2
    denom = (log_y - power_y_mean) ** 2
    power_num += num
    power_denom += denom
    power_table_file.add_row([idx, row["x"], row["y"], log_x, log_y, log_x_sq, log_y_log_x, log_y_pred, num, denom])

power_table_file.add_row(["Суммы", "", sum(row["y"] for row in table), "", "", "", "", "", power_num, power_denom])
power_table_file.add_row(["Средние", "", power_y_mean, "", "", "", "", "", power_num / len(table), power_denom / len(table)])

with open("table_power.txt", "a", encoding="utf-8") as file:
    file.write("\nPower Regression:\n")
    file.write(str(power_table_file))
    file.write(f"\nКоэффициенты степенной регрессии:\n")
    file.write(f"a0 = {power_coefs['a0']}\n")
    file.write(f"a1 = {power_coefs['a1']}\n")
    file.write(f"R^2 = {power_coefs['R_squared']}\n")

plt.xlabel('X')
plt.ylabel('Y')
plt.title('Регрессии')
plt.legend()
plt.show()
