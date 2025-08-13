#include <iostream> 
#include <string> 
#include <cstdlib> 
#include <ctime> 

namespace constants {
	std::string alphabet{ "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ" };
	int L{ 8 };
	int count{ 20 };
}

int returnRandomInt(const int max) {
	return std::rand() % max;
}

std::string returnRandomPassword(const int lenght, const std::string& alphabet) {
	std::string newPassword{};
	for (int i{}; i < lenght; i++) {
		newPassword += alphabet[returnRandomInt(alphabet.length())];
	}
	return newPassword;
}

int main() {
	srand((unsigned)time(0));
	std::setlocale(LC_ALL, "ru");
	for (int i{}; i < constants::count; i++) {
		std::cout << returnRandomPassword(constants::L, constants::alphabet) << "\n";
	}
	return 0;
}