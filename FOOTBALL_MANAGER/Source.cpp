#include "funcs.h"

void main() {
	setlocale(LC_ALL, "Rus");
	int switch_on;
	std::string buff;
	std::string buff_2;
	std::string months[9] = {"Сетябрь", "Октябрь", "Ноябрь", "Декабрь", "Январь", "Февраль", "Март", "Апрель", "Май"};
	std::string komandi[4] = {"Ajax", "Arsenal", "Barcelona", "Liverpool"};
	std::vector<std::string> programm;

	int k_1;
	int k_2;
	int kk{ 0 };
	int ovr_1{ 0 };
	int ovr_2{ 0 };

	while (true) {
		while (true) {                                                   // 
			system("cls");                                               //
			std::cout << "Меню:\n1) Сезон\n2) Улучшение\n3) Выход";      //
			std::cin >> buff;                                            //
			switch_on = get_integer(buff);                               //   Ввод чисел и их проверка
			if (switch_on == 5) continue;                                //
			else break;                                                  //
		}                                                                //
		buff.clear();

		switch (switch_on) {
		case(1): {
			std::ifstream file("Month.txt");                                           //
			getline(file, buff);                                                       //       
			std::cout << months[stoi(buff)] << std::endl;                              //       Месяц
			buff = stoi(buff) + 1;                                                     //
			file.close();                                                              //

			
			srand(time(0));
			while (true) {
				if (komandi->size() == 12) break;

				k_1 = rand() % 5;                                     //
				for (size_t i = 0; i < programm.size(); i++) {        //
					if (programm[i] == komandi[i]) kk++;              //    Выбор команды 1
				}                                                     //
				                                                      //
				if (kk == komandi->size() - 1) continue;              //
				else break;                                           //
			}                                                         //
			std::string komm1 = komandi[k_1];
			komm1.append("_stats.txt");
			std::ifstream file1(komm1);
			for (size_t i = 1; i < 9; i++)
			{
				buff.append(komm1);
			}
			ovr_1 = (static_cast<int>(buff[0]) - 48) * 10 + (static_cast<int>(buff[1]) - 48);



			while (true) {                                          //
				k_2 = rand() % 5;                                   //
				for (size_t i = 0; i < programm.size(); i++) {      //
					if (programm[i] == komandi[i]) kk++;            //
				}                                                   //      Выбор команды 2
				                                                    //
				if (kk == komandi->size() - 1) continue;            //
				else break;                                         //
			}                                                       //
			std::string komm2 = komandi[k_2];
			komm2.append("_stats.txt");
			std::ifstream file2(komm2);


		}

		case(2): {
			// Тут должна быть "прокачка"
		}

		case(3): {
			// Тут должен быть "выход"
		}

		default:
			break;
		};
	}
}