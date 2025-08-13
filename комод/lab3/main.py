import numpy as np
import matplotlib.pyplot as plt
from prettytable import PrettyTable

# Параметры системы
T_y = 1.0  # постоянная времени самолета по крену
N_s = 5.0  # эффективность элеронов
i_delta_s = 10.0
i_omega_x1 = 10.74
i_y = 66.97

# Начальные условия
delta_s_0 = 15  # начальный угол отклонения элерона в радианах
gamma_0 = 2     # начальный угол крена в радианах
omega_x1_0 = 7.0  # начальная угловая скорость крена (рад/с)

# Определяем систему дифференциальных уравнений
def system(t, y):
    delta_s, gamma, omega_x1 = y
    # Вычисляем сигнал управления u
    u = i_delta_s * delta_s + i_omega_x1 * omega_x1 + i_y * gamma
    
    # Уравнения системы
    d_delta_s_dt = -u
    d_gamma_dt = omega_x1
    d_omega_x1_dt = -omega_x1 / T_y + (N_s / T_y) * delta_s
    
    return np.array([d_delta_s_dt, d_gamma_dt, d_omega_x1_dt])

# Реализация метода Рунге-Кутта 4-го порядка
def runge_kutta_4(system, y0, t_span, h, tol=1e-5):
    t0, tf = t_span
    t_values = [t0]
    y_values = [y0]
    t = t0
    y = np.array(y0)
# while t < tf and abs(tf - t) > tol:
    while abs(tf - t) > tol: 
        k1 = h * system(t, y)
        k2 = h * system(t + h / 2, y + k1 / 2)
        k3 = h * system(t + h / 2, y + k2 / 2)
        k4 = h * system(t + h, y + k3)
        y = y + (k1 + 2 * k2 + 2 * k3 + k4) / 6
        t += h
        t_values.append(t)
        y_values.append(y.copy())

    return np.array(t_values), np.array(y_values).T

# Функция для записи таблицы результатов в файл
def write_results_to_file(t_values, y_values, filename="result.txt"):
    table = PrettyTable()
    table.field_names = ["Время (с)", "delta_s (рад)", "gamma (рад)", "omega_x1 (рад/с)"]

    for t, delta_s, gamma, omega_x1 in zip(t_values, y_values[0], y_values[1], y_values[2]):
        table.add_row([f"{t:.2f}", f"{delta_s:.7f}", f"{gamma:.7f}", f"{omega_x1:.7f}"])

    with open(filename, "w", encoding="utf-8") as file:
        file.write(table.get_string())

# Параметры для интегрирования
t_span = (0, 10)  # 10 секунд
h = 0.02          # Шаг интегрирования
y0 = [delta_s_0, gamma_0, omega_x1_0]

# Решаем систему дифференциальных уравнений
t_values, y_values = runge_kutta_4(system, y0, t_span, h)

# Записываем результаты в файл
write_results_to_file(t_values, y_values)

# Строим графики
plt.figure(figsize=(12, 8))

# График delta_s
plt.subplot(3, 1, 1)
plt.plot(t_values, y_values[0], label="delta_s (угол отклонения элерона)")
plt.xlabel("Время (с)")
plt.ylabel("delta_s (рад)")
plt.legend()
plt.grid()

# График gamma
plt.subplot(3, 1, 2)
plt.plot(t_values, y_values[1], label="gamma (угол крена)")
plt.xlabel("Время (с)")
plt.ylabel("gamma (рад)")
plt.legend()
plt.grid()

# График omega_x1
plt.subplot(3, 1, 3)
plt.plot(t_values, y_values[2], label="omega_x1 (угловая скорость крена)")
plt.xlabel("Время (с)")
plt.ylabel("omega_x1 (рад/с)")
plt.legend()
plt.grid()

plt.tight_layout()
plt.show()
