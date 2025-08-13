#include "methods.h"
#include <cstdlib>

int main() {

	double A{ 0.f };
	double B{ 1.f };

	double x_0{ 0.f };
	double y_0{ 1.f };

	printTable(10, x_0, y_0, A, B);
	
	printTable(20, x_0, y_0, A, B);

	// double e = 9 * pow(10, -7);
	double e = 9 * pow(10, -7);
	printSecondTable(10, x_0, y_0, A, B, e);
	e = 1 * pow(10, -8);
	// e = 4.2 * pow(10, -7);
	//e = 1;

	printSecondTable(20, x_0, y_0, A, B, e);

	return 1;
}