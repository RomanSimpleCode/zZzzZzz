#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
#pragma once

// Матрица коэф перед неизвестными
const int matrix_A[4][4] = {
	{2, 1, 1, 1},
	{2, 0, 3, 3},
	{6, 4, -3, 0},
	{4, 5, 0, -3}
};
// Матрица свободных коэф
const int matrix_b[4] = {
	1,
	2,
	0,
	1
};