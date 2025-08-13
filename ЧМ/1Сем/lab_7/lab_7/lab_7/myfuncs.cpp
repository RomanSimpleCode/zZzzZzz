#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include "myfuncs.h"


//Проверка введённой пользователем строки на возможность преобразования в число.
bool checkStrIsNumeric(std::string const& tempStr)
{
	bool negative_number{ false }, separator{ false };
	for (int i{}; i < tempStr.length(); i++)
	{
		if ((i == 0) && (tempStr[i] == '-'))
		{
			negative_number = true;
			continue;
		}
		if (!separator && i != 0 && (i != tempStr.length() - 1) && (tempStr[i] == '.' || tempStr[i] == ',' || tempStr[i] == '/'))
		{
			separator = true;
			continue;
		}
		if ((tempStr[i] < '0') || (tempStr[i] > '9'))
			return false;
	}
	return !tempStr.empty();
}
//Преобразование введённой пользователем строки в число.
long double convertStrToNumber(std::string convertStr)
{
	long double number{}, number_for_fraction{};
	bool negative_number{ false }, fraction{ false };
	int separator_index{ -1 }, k{};
	for (int i{}; i < convertStr.length(); i++)
	{
		if (convertStr[i] == '.' || convertStr[i] == ',' || convertStr[i] == '/')
		{
			if (convertStr[i] == '/') fraction = true;
			separator_index = i;
			break;
		}
	}
	for (int i{}; i < convertStr.length(); i++)
	{
		if ((i == 0) && convertStr[i] == '-')
		{
			negative_number = true;
			continue;
		}
		if (convertStr[i] == '.' || convertStr[i] == ',' || convertStr[i] == '/')
			continue;
		if (separator_index == -1)
			number += static_cast<long double>(convertStr[i] - '0') * pow(10, convertStr.length() - i - 1);
		else
			if (!fraction)
				number += static_cast<long double>(convertStr[i] - '0') * pow(10, (i < separator_index) ? (convertStr.length() - i - 1 - 1) : (convertStr.length() - i - 1));
			else
			{
				i < separator_index ? number += static_cast<long double>(convertStr[i] - '0')* pow(10, separator_index - i - 1)
					: number_for_fraction += static_cast<long double>(convertStr[i] - '0') * pow(10, convertStr.length() - separator_index - 1 - k - 1);
				if (i > separator_index) k++;
			}
	}
	if (separator_index != -1 && !fraction)
		number /= pow(10, convertStr.length() - separator_index - 1);
	if (!fraction)
		return negative_number ? static_cast<long double>(-number) : static_cast<long double>(number);
	else
		return negative_number ? static_cast<long double>(-number / number_for_fraction) : static_cast<long double>(number / number_for_fraction);
}

//Вывод шапки таблицы.
void printTable()
{
	std::cout << std::string(86, '_') << std::endl;
	std::cout << "|" << std::setw(10) << "2n" <<
		"|" << std::setw(10) << "2m" <<
		"|" << std::setw(15) << "Iточн." <<
		"|" << std::setw(15) << "Iкуб.ф.с." <<
		"|" << std::setw(25) << "     |Iточн. - Iкуб.ф.с.|     " <<
		"|" << std::endl;
	std::cout << std::string(86, '_') << std::endl;
}

//Получение значения n и m соответственно от пользователя.
int get_n_m_values(const char& n_or_m, const int& i)
{
	while (true)
	{
		if (n_or_m == 'n')
			std::cout << "Введите значение 2n_" << i + 1 << ": ";
		else
			std::cout << "Введите значение 2m_" << i + 1 << ": ";
		std::string str_n_or_m_value{};
		std::getline(std::cin, str_n_or_m_value);
		if (checkStrIsNumeric(str_n_or_m_value))
		{
			long double n_or_m_value{ convertStrToNumber(str_n_or_m_value) };
			if (n_or_m_value <= 0 || static_cast<int>(n_or_m_value) != n_or_m_value || static_cast<int>(n_or_m_value) % 2 != 0)
			{
				if (n_or_m == 'n')
					std::cout << "Значение 2n должно быть > 0 и являться целым четным числом! Повторите ввод." << std::endl;
				else
					std::cout << "Значение 2m должно быть > 0 и являться целым четным числом! Повторите ввод." << std::endl;
			}
			else
				return static_cast<int>(n_or_m_value / 2);
		}
		else
			std::cout << "Вы ввели не число! Повторите ввод." << std::endl;
	}
}
