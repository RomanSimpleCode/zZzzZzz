#include <cmath>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <vector>

#include "Constants.h"

struct Coordinate
{
    double x{};
    double y{};
};

double calculateFunction(double x, double y)
{
    return (x * (y + 3));
}

double calculateExactValue(double x)
{
    return (4 * std::exp(x * x / 2) - 3);
}

double calculateEulerValue(double previousY, double x, double step)
{
    return (previousY + step * calculateFunction(x, previousY));
}

double calculateRungeKuttValue(double previousY, double x, double step)
{
    double k1i{ step * calculateFunction(x, previousY) };
    double k2i{ step * calculateFunction(x + step / 2.0, previousY + k1i / 2.0) };
    double k3i{ step * calculateFunction(x + step / 2.0, previousY + k2i / 2.0) };
    double k4i{ step * calculateFunction(x + step, previousY + k3i) };

    return previousY + 1.0 / 6.0 * (k1i + 2 * k2i + 2 * k3i + k4i);
}

double calculateAdamsValue(int currentIndex, const std::vector<Coordinate>& values, double step)
{
    return (values[currentIndex].y + step / 24.0 *
        (55 * calculateFunction(values[currentIndex].x, values[currentIndex].y) -
            59 * calculateFunction(values[currentIndex - 1].x, values[currentIndex - 1].y) +
            37 * calculateFunction(values[currentIndex - 2].x, values[currentIndex - 2].y) -
            9 * calculateFunction(values[currentIndex - 3].x, values[currentIndex - 3].y)));
}

std::vector<Coordinate> getExactValueCalculations(int numberOfIterations, double step)
{
    std::vector<Coordinate> values(numberOfIterations + 1);
    values[0].x = constants::x0;
    values[0].y = constants::y0;

    for (int i{ 1 }; i <= numberOfIterations; ++i)
    {
        values[i].x = values[i - 1].x + step;
        values[i].y = calculateExactValue(values[i].x);
    }

    return values;
}

std::vector<Coordinate> getEulerCalculations(int numberOfIterations, double step)
{
    std::vector<Coordinate> values(numberOfIterations + 1);
    values[0].x = constants::x0;
    values[0].y = constants::y0;

    for (int i{ 1 }; i <= numberOfIterations; ++i)
    {
        values[i].x = values[i - 1].x + step;
        values[i].y = calculateEulerValue(values[i - 1].y, values[i - 1].x, step);
    }

    return values;
}

std::vector<Coordinate> getRungeKuttCalculations(int numberOfIterations, double step)
{
    std::vector<Coordinate> values(numberOfIterations + 1);
    values[0].x = constants::x0;
    values[0].y = constants::y0;

    for (int i{ 1 }; i <= numberOfIterations; ++i)
    {
        values[i].x = values[i - 1].x + step;
        values[i].y = calculateRungeKuttValue(values[i - 1].y, values[i - 1].x, step);
    }

    return values;
}

std::vector<Coordinate> getAdamsCalculations(int numberOfIterations, double step)
{
    std::vector<Coordinate> values(numberOfIterations + 1);
    values[0].x = constants::x0;
    values[0].y = constants::y0;

    for (int i{ 1 }; i <= numberOfIterations; ++i)
    {
        values[i].x = values[i - 1].x + step;
        if (i <= 3)
            values[i].y = calculateRungeKuttValue(values[i - 1].y, values[i - 1].x, step);
        else
            values[i].y = calculateAdamsValue(i - 1, values, step);
    }

    return values;
}

void performCalculations(int numberOfIterations)
{
    double step{ (constants::b - constants::a) / numberOfIterations };

    std::vector<Coordinate> exactValues{ getExactValueCalculations(numberOfIterations, step) };
    std::vector<Coordinate> eulerValues{ getEulerCalculations(numberOfIterations, step) };
    std::vector<Coordinate> rungeKuttValues{ getRungeKuttCalculations(numberOfIterations, step) };
    std::vector<Coordinate> adamsValues{ getAdamsCalculations(numberOfIterations, step) };

    // Выведение таблицы
    std::cout << "\n\n	n = " << numberOfIterations << std::endl;
    std::cout << std::string(175 + 9, '_') << std::endl;
    std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << "x_i" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "y_i" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "y_i_E" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "|y_i_E - y_i|" <<
        "|" << std::setw(30 - 5) << std::setprecision(10) << "y_i_R_K" <<
        "|" << std::setw(30 - 5) << std::setprecision(10) << "|y_i_R_K - y_i|" <<
        "|" << std::setw(30 - 5) << std::setprecision(10) << "y_i_A" <<
        "|" << std::setw(30 - 5) << std::setprecision(10) << "|y_i_A - y_i|" <<
        "|" << std::endl;
    std::cout << std::string(175 + 9, '_') << std::endl;

    for (int i{}; i <= numberOfIterations; i++) {
        std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << exactValues[i].x <<
            "|" << std::setw(15 + 5) << std::setprecision(10) << exactValues[i].y <<
            "|" << std::setw(15 + 5) << std::setprecision(10) << eulerValues[i].y <<
            "|" << std::setw(15 + 5) << std::setprecision(10) << std::abs(exactValues[i].y - eulerValues[i].y) <<
            "|" << std::setw(30 - 5) << std::setprecision(10) << rungeKuttValues[i].y <<
            "|" << std::setw(30 - 5) << std::setprecision(10) << std::abs(exactValues[i].y - rungeKuttValues[i].y) <<
            "|" << std::setw(30 - 5) << std::setprecision(10) << adamsValues[i].y <<
            "|" << std::setw(30 - 5) << std::setprecision(10) << std::abs(exactValues[i].y - adamsValues[i].y) <<
            "|" << std::endl;
        std::cout << std::string(175 + 9, '_') << std::endl;
    }
}

void runRungeKuttWithChangingStep(int n, double epsilon)
{
    double step{ (constants::b - constants::a) / n };

    std::vector<Coordinate> rungeKuttValues(200);
    std::vector<Coordinate> rungeKuttValues2H(200);
    std::vector<Coordinate> exactValues(200);

    double currentX{ constants::x0 };
    exactValues[0].x = constants::x0;
    exactValues[0].y = constants::y0;
    rungeKuttValues[0].x = constants::x0;
    rungeKuttValues[0].y = constants::y0;
    rungeKuttValues2H[0].x = constants::x0;
    rungeKuttValues2H[0].y = constants::y0;

    double difference{ std::abs(exactValues[0].y - rungeKuttValues[0].y) };
    double difference2H{};

    std::cout << "\n\n	n = " << n << "   e = " << epsilon << std::endl;
    std::cout << std::string(95 + 20 * 2 + 6 + 2, '_') << std::endl;
    std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << "x_i" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "y_i" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "yiRK(h)" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "|yi-yiRK|" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "yiRK(2h)" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "|yiRK(2h)-yiRK(h)|" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "h" <<
        "|" << std::endl;
    std::cout << std::string(95 + 20 * 2 + 6 + 2, '_') << std::endl;

    std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << exactValues[0].x <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << exactValues[0].y <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << rungeKuttValues[0].y <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << difference <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << step <<
        "|" << std::endl;
    std::cout << std::string(95 + 20 * 2 + 6 + 2, '_') << std::endl;

    exactValues[1].x = exactValues[0].x + step;
    exactValues[1].y = calculateExactValue(exactValues[1].x);

    rungeKuttValues[1].x = rungeKuttValues[0].x + step;
    rungeKuttValues[1].y = calculateRungeKuttValue(rungeKuttValues[0].y, rungeKuttValues[0].x, step);
    difference = std::abs(exactValues[1].y - rungeKuttValues[1].y);

    std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << exactValues[1].x <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << exactValues[1].y <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << rungeKuttValues[1].y <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << difference <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << "" <<
        "|" << std::setw(15 + 5) << std::setprecision(10) << step <<
        "|" << std::endl;
    std::cout << std::string(95 + 20 * 2 + 6 + 2, '_') << std::endl;

    currentX = exactValues[1].x;

    for (int i{ 2 }; currentX < 1; i += 2)
    {
        exactValues[i].x = exactValues[i - 1].x + step;
        exactValues[i].y = calculateExactValue(exactValues[i].x);

        rungeKuttValues[i].x = rungeKuttValues[i - 1].x + step;
        rungeKuttValues[i].y = calculateRungeKuttValue(rungeKuttValues[i - 1].y, rungeKuttValues[i - 1].x, step);
        difference = std::abs(exactValues[i].y - rungeKuttValues[i].y);

        rungeKuttValues2H[i].x = rungeKuttValues2H[i - 2].x + step * 2;
        rungeKuttValues2H[i].y = calculateRungeKuttValue(rungeKuttValues2H[i - 2].y, rungeKuttValues2H[i - 2].x, step * 2);
        difference2H = std::abs(rungeKuttValues[i].y - rungeKuttValues2H[i].y);

        std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << exactValues[i].x <<
            "|" << std::setw(15 + 5) << std::setprecision(10) << exactValues[i].y <<
            "|" << std::setw(15 + 5) << std::setprecision(10) << rungeKuttValues[i].y <<
            "|" << std::setw(15 + 5) << std::setprecision(10) << difference <<
            "|" << std::setw(15 + 5) << std::setprecision(10) << rungeKuttValues2H[i].y <<
            "|" << std::setw(15 + 5) << std::setprecision(10) << difference2H <<
            "|" << std::setw(15 + 5) << std::setprecision(10) << step <<
            "|" << std::endl;
        std::cout << std::string(95 + 20 * 2 + 6 + 2, '_') << std::endl;

        if (difference2H >= epsilon)
        {
            i -= 2;
            step /= 2;
            difference = std::abs(exactValues[i].y - rungeKuttValues[i].y);

            std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << exactValues[i].x <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << exactValues[i].y <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << rungeKuttValues[i].y <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << difference <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << "" <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << "" <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << step <<
                "|" << std::endl;
            std::cout << std::string(95 + 20 * 2 + 6 + 2, '_') << std::endl;
        }

        if (exactValues[i].x + step < constants::b)
        {
            exactValues[i + 1].x = exactValues[i].x + step;
            exactValues[i + 1].y = calculateExactValue(exactValues[i + 1].x);

            rungeKuttValues[i + 1].x = rungeKuttValues[i].x + step;
            rungeKuttValues[i + 1].y = calculateRungeKuttValue(rungeKuttValues[i].y, rungeKuttValues[i].x, step);
            difference = std::abs(exactValues[i + 1].y - rungeKuttValues[i + 1].y);

            std::cout << "|" << std::setw(10 + 5) << std::setprecision(10) << exactValues[i + 1].x <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << exactValues[i + 1].y <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << rungeKuttValues[i + 1].y <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << difference <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << "" <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << "" <<
                "|" << std::setw(15 + 5) << std::setprecision(10) << step <<
                "|" << std::endl;
            std::cout << std::string(95 + 20 * 2 + 6 + 2, '_') << std::endl;
        }
        else
            break;

        currentX = exactValues[i + 1].x;
    }

    std::cout << '\n';
}

int main()
{
    system("color F0");

    performCalculations(10);
    performCalculations(20);
    runRungeKuttWithChangingStep(10, 5e-6);
    runRungeKuttWithChangingStep(20, 5e-7);

    return 0;
}
