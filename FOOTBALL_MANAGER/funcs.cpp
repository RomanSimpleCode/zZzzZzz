#include "funcs.h"

int get_integer(std::string buff) {
	if (buff.length() > 1) return 5;
	else;

	if (buff != "1" && buff != "2" && buff != "3") return 5;
	else {
		if (buff == "1") return 1;

		if (buff == "2") return 2;

		if (buff == "3") return 3;
	}
}

