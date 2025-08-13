#include "func.h"
#include <math.h>

double f(const double current_x, const double current_y) {
	return current_x * (current_y + 3.f);
}

double y(const double x) {
	return 4.f * exp((pow(x, 2) / 2.f)) - 3.f;
}