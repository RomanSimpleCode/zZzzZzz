import tkinter as tk
from tkinter import ttk
import numpy as np
import matplotlib.pyplot as plt
import os

# Константы
a = -0.3
b = 2

# Функция f(x)
def f(x):
    return x - np.log(x + 1)

# Метод равномерного поиска
def uniform_search():
    try:
        # Получаем значение epsilon от пользователя
        epsilon = float(epsilon_entry.get())
        if epsilon <= 0 or epsilon > (b - a):
            raise ValueError("Некорректное значение epsilon")
        
        # Вычисление числа интервалов
        n = int((b - a) / epsilon)
        x_vals = np.linspace(a, b, n + 1)  # Точки разбиения
        f_vals = f(x_vals)  # Значения функции

        # Поиск минимального значения
        min_index = np.argmin(f_vals)
        x_min = x_vals[min_index]
        f_min = f_vals[min_index]

        # Очищаем файл, если он существует
        file_path = "result_1.txt"
        if os.path.exists(file_path):
            os.remove(file_path)

        # Сохранение результатов в файл
        with open(file_path, "w") as file:
            file.write("n\t\t x\t\t\t f(x)\n")
            for i, (x_val, f_val) in enumerate(zip(x_vals, f_vals)):
                file.write(f"{i}\t {x_val:.6f}\t {f_val:.6f}\n")

        # Создание графика
        plt.figure(figsize=(8, 6))
        plt.plot(x_vals, f_vals, label="f(x) = ln(x+1)", marker="o")
        plt.scatter(x_min, f_min, color="red", label=f"Min: x={x_min:.3f}, f(x)={f_min:.3f}")
        plt.axvline(x_min, color="red", linestyle="--", alpha=0.7)
        plt.title("График функции")
        plt.xlabel("x")
        plt.ylabel("f(x)")
        plt.legend()
        plt.grid()

        # Добавляем текст с n под графиком
        plt.text(0.9, -0.1, f"n = {n}", fontsize=12, ha="center", transform=plt.gca().transAxes)

        # Показ графика
        plt.show()

    except ValueError as e:
        # Если введено некорректное значение epsilon, выводим сообщение
        error_label.config(text=f"Ошибка: {str(e)}", fg="red")


def radix_search():
    try:
        # Получаем значение epsilon от пользователя
        epsilon = float(epsilon_entry.get())
        if epsilon <= 0 or epsilon > (b - a):
            raise ValueError("Некорректное значение epsilon")

        # Результаты для записи и визуализации
        x_vals = []  # Массив для значений x
        f_vals = []  # Массив для значений f(x)
        iterations = 0  # Счётчик итераций
        
		# Шаг 0: Задать начальные парметры
        h = (b - a) / 4
        x_0 = a
        f_0 = f(x_0)

        while True:
            iterations += 1
            # Шаг 1: Найти очередную точку x_1 и вычислить f(x_1)
            x_1 = x_0 + h
            f_1 = f(x_1)

            # Шаг 2: Сравнение значений функции
            if f_0 > f_1:  
                # Шаг 3: Положить x_1 = x_0
                x_1 = x_0
                f_0 = f_1
                
				# Шаг 3.1: Проверка условия a < x_0 < b
                if not (a < x_0 < b):
                    # Если x_0 выходит за пределы, завершаем поиск
                    break
                
            # Шаг 4: Проверка условия окончания поиска
            if abs(h) <= epsilon:
                x_vals.append(x_0)
                f_vals.append(f_0)
                break
            else:
                # Шаг 5: Изменение направления и шага поиска
                h = -h / 4
                x_0 = x_1
                f_0 = f_1
                x_vals.append(x_0)
                f_vals.append(f_0)
                continue

        # Сохранение результата
        file_path = "result_2.txt"
        with open(file_path, "w") as file:
            file.write("n\t x\t\t\t f(x)\n")
            for i, (x_val, f_val) in enumerate(zip(x_vals, f_vals)):
                file.write(f"{i}\t {x_val:.6f}\t {f_val:.6f}\n")

        # График
        plt.figure(figsize=(8, 6))
        plt.plot(x_vals, f_vals, label="Поиск поразрядный", marker="o")
        plt.scatter(x_vals[-1], f_vals[-1], color="red", label=f"Min: x={x_vals[-1]:.3f}, f(x)={f_vals[-1]:.3f}")
        plt.axvline(x_vals[-1], color="red", linestyle="--", alpha=0.7)
        plt.title("График поразрядного поиска")
        plt.xlabel("x")
        plt.ylabel("f(x)")
        plt.legend()
        plt.grid()
        plt.show()
        
		# График
        if x_vals and f_vals:
            plt.figure(figsize=(8, 6))
            plt.plot(x_vals, f_vals, label="Поиск поразрядный", marker="o")
            plt.scatter(x_vals[-1], f_vals[-1], color="red", label=f"Min: x={x_vals[-1]:.3f}, f(x)={f_vals[-1]:.3f}")
            plt.axvline(x_vals[-1], color="red", linestyle="--", alpha=0.7)
            plt.title("График поразрядного поиска")
            plt.xlabel("x")
            plt.ylabel("f(x)")
            plt.legend()
            plt.grid()
            plt.show()
        else:
             print("Ошибка: списки x_vals или f_vals пусты.")

    except ValueError as e:
        # Если введено некорректное значение epsilon, выводим сообщение
        error_label.config(text=f"Ошибка: {str(e)}", fg="red")

# Создание основного окна
root = tk.Tk()
root.title("Оптимизация функции")
root.geometry("400x300")

# Заголовок
label = tk.Label(root, text="f(x) = ln(x + 1) на [-0,3; 2]", font=("Arial", 14), wraplength=380, justify="center")
label.pack(pady=10)

# Поле для ввода epsilon
epsilon_label = tk.Label(root, text="Введите ε (точность):", font=("Arial", 12))
epsilon_label.pack(pady=5)

epsilon_entry = tk.Entry(root, font=("Arial", 12))
epsilon_entry.pack(pady=5)
epsilon_entry.configure(state="normal")
epsilon_entry.insert(0, "0.1")  # Значение по умолчанию

# Метка для сообщений об ошибках
error_label = tk.Label(root, text="", font=("Arial", 12))
error_label.pack(pady=5)

# Кнопка "Метод равномерного поиска"
button_uniform = tk.Button(root, text="Метод равномерного поиска", font=("Arial", 12), command=uniform_search)
button_uniform.pack(pady=10)
# Добавление кнопки "Метод поразрядного поиска"
button_radix = tk.Button(root, text="Метод поразрядного поиска", font=("Arial", 12), command=radix_search)
button_radix.pack(pady=10)

# Запуск приложения
root.mainloop()
