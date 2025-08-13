#include "Circle_class.h"
#include "Rectangles_class.h"
#include "Text_class.h"
#include "Mn.h"
#include <time.h>

int main() {
	sf::ContextSettings settings;    // Для того, чтобы круги не "резали" глаза
	settings.antialiasingLevel = 8;

	sf::RenderWindow window(sf::VideoMode(1400, 900), "1st lab", sf::Style::Default, settings); // создание окна и его параметры

	srand(time(NULL));
	int pressed{ 0 }; // Исправление проблемы двойного нажатия
	int page{ 0 }; // Отсчёт страниц
	int counter{ 0 };
	int counter_1{ 0 };
	int buff_1{ 0 };
	int buff_2{ 0 };
	int buff_3{ 0 };
	bool deleteRectanglePressed{ 0 };
	bool deleteCirclePressed{ 0 };
	bool deletePolygonPressed{ 0 };

	// Для каждой страницы свои кнопки
	std::vector<Rectangles*>pageZero;  // Меню
	std::vector<Rectangles*>pageOne;   // Кнопки "Create", "Delete", "Change shapes"
	std::vector<Rectangles*>pageTwo;   // После нажатия на кнопку "Create"
	std::vector<Rectangles*>pageThree; // После нажатия на кнопку "Delete"
	std::vector<Rectangles*>pageFour;  // После нажатия на кнопку "Change Circles"
	std::vector<Rectangles*>pageFive;
	std::vector<Rectangles*>pageSix;
	std::vector<Rectangles*>pageSeven;

	std::vector<Text*>textPageZero; // Для каждой страницы свой текст
	std::vector<Text*>textPageOne;
	std::vector<Text*>textPageTwo;
	std::vector<Text*>textPageThree;
	std::vector<Text*>textPageFour;
	std::vector<Text*>textPageFive;
	std::vector<Text*>textPageSix;
	std::vector<Text*>textPageSeven;

	std::vector<Circles*>sglazivanie; // Для "красоты" в меню

	std::vector<std::vector<Rectangles*>>rectangleButton = { pageZero, pageOne, pageTwo, pageThree, pageFour, pageFive, pageSix, pageSeven};
	std::vector<std::vector<Text*>>textButton = {textPageZero ,textPageOne, textPageTwo, textPageThree, textPageFour, textPageFive, textPageSix, textPageSeven};

	std::vector<Circles*>userCircles;        // Для хранения созданных фигур
	std::vector<Rectangles*>userRectangles;
	std::vector<Mn*>userPolygons;


	Mn* mn; // // int x, int y, int radius, int color_1, int color_2, int color_3
	Circles* circl; // int x, int y, int radius, int color_1, int color_2, int color_3
	Rectangles* rec; // int x, int y, float a, float b, int color_1, int color_2, int color_3
	Text* tex; // int size, int color_1, int color_2, int color_3, std::string string, int x, int y

	rec = new Rectangles(0, 0, 1400, 900, 190, 125, 120); // ФОН
	rectangleButton[0].push_back(rec); // [0]
	rectangleButton[1].push_back(rec); // [0]
	rectangleButton[2].push_back(rec); // [0]
	rectangleButton[3].push_back(rec); // [0]
	rectangleButton[4].push_back(rec); // [0]
	rectangleButton[5].push_back(rec); // [0]
	rectangleButton[6].push_back(rec); // [0]
	rectangleButton[7].push_back(rec); // [0]

	tex = new Text(110, 255, 0, 0, "MENU", 550, 250); // Текст меню
	textButton[0].push_back(tex); // [0]


	rec = new Rectangles(617, 450, 200, 100, 90, 225, 120); // Кнопка старт
	rectangleButton[0].push_back(rec); // [1]

	circl = new Circles(767, 450, 50, 90, 225, 120); // Сглаживание для кнопки старт
	sglazivanie.push_back(circl); // [0]
	 
	circl = new Circles(567, 450, 50, 90, 225, 120); // Сглаживание для кнопки старт
	sglazivanie.push_back(circl); // [1]

	tex = new Text(55, 255, 0, 0, "START", 621, 465); // Текст для кнопки старт
	textButton[0].push_back(tex); // [1]


	rec = new Rectangles(617, 590, 200, 100, 90, 225, 120); // Кнопка выход
	rectangleButton[0].push_back(rec); // [2]

	circl = new Circles(767, 590, 50, 90, 225, 120); // Сглаживание для кнопки выход
	sglazivanie.push_back(circl); // [1]

	circl = new Circles(567, 590, 50, 90, 225, 120); // Сглаживание для кнопки выход
	sglazivanie.push_back(circl); // [2]

	tex = new Text(57, 255, 0, 0, "EXIT", 642, 607); // Текст для кнопки выход
	textButton[0].push_back(tex); // [2]



	rec = new Rectangles(600, 100, 700, 700, 255, 255, 255); // Клиентская зона
	rectangleButton[1].push_back(rec); // [1]
	rectangleButton[2].push_back(rec); // [1]
	rectangleButton[3].push_back(rec); // [1]
	rectangleButton[4].push_back(rec); // [1]
	rectangleButton[5].push_back(rec); // [1]
	rectangleButton[6].push_back(rec); // [1]
	rectangleButton[7].push_back(rec); // [1]

	rec = new Rectangles(25, 7, 50, 35, 90, 225, 120); // Кнопка возврата "<-"
	rectangleButton[1].push_back(rec); // [2]
	rectangleButton[2].push_back(rec); // [2]
	rectangleButton[3].push_back(rec); // [2]
	rectangleButton[4].push_back(rec); // [2]
	rectangleButton[5].push_back(rec); // [2]
	rectangleButton[6].push_back(rec); // [2]
	rectangleButton[7].push_back(rec); // [2]

	tex = new Text(38, 255, 0, 0, "<-", 25, 0); // текст для кнопки "<-"
	textButton[1].push_back(tex);  // [0]
	textButton[2].push_back(tex);  // [0]
	textButton[3].push_back(tex);  // [0]
	textButton[4].push_back(tex);  // [0]
	textButton[5].push_back(tex);  // [0]
	textButton[6].push_back(tex);  // [0]
	textButton[7].push_back(tex);  // [0]

	rec = new Rectangles(25, 100, 205, 70, 90, 225, 120); // Кнопка "Create"
	rectangleButton[1].push_back(rec); // [3]
	rectangleButton[2].push_back(rec); // [3]
	rectangleButton[4].push_back(rec); // [3]

	tex = new Text(45, 255, 0, 0, "CREATE", 37, 105); // Текст для кнопки "Create"
	textButton[1].push_back(tex); // [1]

	tex = new Text(30, 255, 0, 0, "create\nrectangle", 33, 100); // Текст для кнопки "create rectangle"
	textButton[2].push_back(tex); // [1]

	tex = new Text(30, 255, 0, 0, "change\nrectangle", 33, 100);
	textButton[4].push_back(tex); // [1]

	rec = new Rectangles(280, 100, 205, 70, 90, 225, 120); // Кнопка "DELETE"
	rectangleButton[1].push_back(rec); // [4]
	rectangleButton[2].push_back(rec); // [4]
	rectangleButton[4].push_back(rec); // [4]

	tex = new Text(45, 255, 0, 0, "DELETE", 290, 105); // Текст для кнопки "Delete"
	textButton[1].push_back(tex); // [2]

	tex = new Text(32, 255, 0, 0, "create\ncircle", 317, 97); // Текст для кнопки "create circle"
	textButton[2].push_back(tex); // [2]

	tex = new Text(32, 255, 0, 0, "change\ncircle", 317, 97);
	textButton[4].push_back(tex); // [2]

	rec = new Rectangles(25, 200, 205, 70, 90, 225, 120); // Кнопка "Change Shapes"
	rectangleButton[1].push_back(rec); // [5]
	rectangleButton[2].push_back(rec); // [5]
	rectangleButton[4].push_back(rec); // [5]

	tex = new Text(30, 255, 0, 0, "change\nshapes", 55, 195); // Текст для кнопки "Change Shapes"
	textButton[1].push_back(tex); // [3]
	
	tex = new Text(30, 255, 0, 0, " create \npolygon", 55, 195);
	textButton[2].push_back(tex); // [3]  

	rec = new Rectangles(25, 200, 205, 70, 90, 225, 120);
	rectangleButton[3].push_back(rec); // [3]

	tex = new Text(30, 255, 0, 0, "\t delete \t\nrectangle", 30, 196);
	textButton[3].push_back(tex); // [1]

	rec = new Rectangles(280, 200, 205, 70, 90, 225, 120); 
	rectangleButton[3].push_back(rec); // [4]

	tex = new Text(30, 255, 0, 0, "delete\ncircle", 322, 196);
	textButton[3].push_back(tex); // [2]

	rec = new Rectangles(265, 100, 70, 70, 90, 225, 120);
	rectangleButton[3].push_back(rec); // [5]

	tex = new Text(70, 255, 0, 0, std::to_string(counter), 265, 90);
	textButton[3].push_back(tex); // [3]

	rec = new Rectangles(165, 100, 70, 70, 90, 225, 120);
	rectangleButton[3].push_back(rec); // [6]

	tex = new Text(70, 255, 0, 0, "<", 165, 90);
	textButton[3].push_back(tex); // [4]

	rec = new Rectangles(365, 100, 70, 70, 90, 225, 120);
	rectangleButton[3].push_back(rec); // [7]

	tex = new Text(70, 255, 0, 0, ">", 370, 90);
	textButton[3].push_back(tex); // [5]

	rec = new Rectangles(265, 450, 70, 70, 90, 225, 120);
	rectangleButton[3].push_back(rec); // [8]

	tex = new Text(70, 255, 0, 0, "x", 273, 441);
	textButton[3].push_back(tex); // [6]

	rec = new Rectangles(25, 300, 205, 70, 90, 225, 120);
	rectangleButton[3].push_back(rec); // [9]

	tex = new Text(30, 255, 0, 0, " delete \npolygon", 39, 296);
	textButton[3].push_back(tex); // [7]


	
	tex = new Text(50, 255, 0, 0, "\t change \t\nrectangle", 120, 50);
	textButton[5].push_back(tex); // [1]

	rec = new Rectangles(185, 250, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [3]
	rectangleButton[6].push_back(rec); // [3]
	rectangleButton[7].push_back(rec); // [3]

	tex = new Text(30, 255, 0, 0, "<", 187, 247);
	textButton[5].push_back(tex); // [2]
	textButton[6].push_back(tex); // [2]
	textButton[7].push_back(tex); // [2]

	rec = new Rectangles(225, 210, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [4]
	rectangleButton[6].push_back(rec); // [4]
	rectangleButton[7].push_back(rec); // [4]

	tex = new Text(30, 255, 0, 0, "V", 252, 243);
	tex->text->rotate(180);
	textButton[5].push_back(tex); // [3]
	textButton[6].push_back(tex); // [3]
	textButton[7].push_back(tex); // [3]

	rec = new Rectangles(225, 290, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [5]
	rectangleButton[6].push_back(rec); // [5]
	rectangleButton[7].push_back(rec); // [5]

	tex = new Text(30, 255, 0, 0, "V", 227, 288);
	textButton[5].push_back(tex); // [4]
	textButton[6].push_back(tex); // [4]
	textButton[7].push_back(tex); // [4]

	rec = new Rectangles(265, 250, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [6]
	rectangleButton[6].push_back(rec); // [6]
	rectangleButton[7].push_back(rec); // [6]

	tex = new Text(30, 255, 0, 0, ">", 267, 247);
	textButton[5].push_back(tex); // [5]
	textButton[6].push_back(tex); // [5]
	textButton[7].push_back(tex); // [5]


	rec = new Rectangles(185, 400, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [7]

	tex = new Text(30, 255, 0, 0, "<", 187, 397);
	textButton[5].push_back(tex); // [6]

	rec = new Rectangles(225, 360, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [8]

	tex = new Text(30, 255, 0, 0, "V", 252, 393);
	tex->text->rotate(180);
	textButton[5].push_back(tex); // [7]

	rec = new Rectangles(225, 440, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [9]

	tex = new Text(30, 255, 0, 0, "V", 227, 438);
	textButton[5].push_back(tex); // [8]

	rec = new Rectangles(265, 400, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [10]

	tex = new Text(30, 255, 0, 0, ">", 267, 397);
	textButton[5].push_back(tex); // [9]


	rec = new Rectangles(415, 400, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [11]

	tex = new Text(30, 255, 0, 0, "<", 417, 397);
	textButton[5].push_back(tex); // [10]

	rec = new Rectangles(375, 360, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [12]

	tex = new Text(30, 255, 0, 0, "V", 377, 357);
	textButton[5].push_back(tex); // [11]

	rec = new Rectangles(375, 440, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [13]

	tex = new Text(30, 255, 0, 0, "V", 402, 473);
	tex->text->rotate(180);
	textButton[5].push_back(tex); // [12]

	rec = new Rectangles(335, 400, 30, 30, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [14]

	tex = new Text(30, 255, 0, 0, ">", 337, 397);
	textButton[5].push_back(tex); // [13]



	rec = new Rectangles(275, 550, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [15]
	rectangleButton[6].push_back(rec); // [15]
	rectangleButton[7].push_back(rec); // [15]

	tex = new Text(35, 255, 0, 0, std::to_string(counter), 275, 550);
	textButton[5].push_back(tex); // [14]
	textButton[6].push_back(tex); // [14]
	textButton[7].push_back(tex); // [14]

	rec = new Rectangles(205, 550, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [16]
	rectangleButton[6].push_back(rec); // [16]
	rectangleButton[7].push_back(rec); // [16]

	tex = new Text(50, 255, 0, 0, "<", 207, 547);
	textButton[5].push_back(tex); // [15]
	textButton[6].push_back(tex); // [15]
	textButton[7].push_back(tex); // [15]

	rec = new Rectangles(345, 550, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [17]
	rectangleButton[6].push_back(rec); // [17]
	rectangleButton[7].push_back(rec); // [17]

	tex = new Text(50, 255, 0, 0, ">", 347, 547);
	textButton[5].push_back(tex); // [16]
	textButton[6].push_back(tex); // [16]
	textButton[7].push_back(tex); // [16]

	rec = new Rectangles(275, 640, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [18]
	rectangleButton[6].push_back(rec); // [18]
	rectangleButton[7].push_back(rec); // [18]

	tex = new Text(25, 255, 0, 0, std::to_string(buff_1), 275, 640);
	textButton[5].push_back(tex); // [17]
	textButton[6].push_back(tex); // [17]
	textButton[7].push_back(tex); // [17]

	rec = new Rectangles(205, 640, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [19]
	rectangleButton[6].push_back(rec); // [19]
	rectangleButton[7].push_back(rec); // [19]

	tex = new Text(50, 255, 0, 0, "<", 207, 637);
	textButton[5].push_back(tex); // [18]
	textButton[6].push_back(tex); // [18]
	textButton[7].push_back(tex); // [18]

	rec = new Rectangles(345, 640, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [20]
	rectangleButton[6].push_back(rec); // [20]
	rectangleButton[7].push_back(rec); // [20]

	tex = new Text(50, 255, 0, 0, ">", 347, 637);
	textButton[5].push_back(tex); // [19]
	textButton[6].push_back(tex); // [19]
	textButton[7].push_back(tex); // [19]

	rec = new Rectangles(275, 700, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [21]
	rectangleButton[6].push_back(rec); // [21]
	rectangleButton[7].push_back(rec); // [21]

	tex = new Text(25, 255, 0, 0, std::to_string(buff_2), 275, 700);
	textButton[5].push_back(tex); // [20]
	textButton[6].push_back(tex); // [20]
	textButton[7].push_back(tex); // [20]

	rec = new Rectangles(205, 700, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [22]
	rectangleButton[6].push_back(rec); // [22]
	rectangleButton[7].push_back(rec); // [22]

	tex = new Text(50, 255, 0, 0, "<", 207, 697);
	textButton[5].push_back(tex); // [21]
	textButton[6].push_back(tex); // [21]
	textButton[7].push_back(tex); // [21]

	rec = new Rectangles(345, 700, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [23]
	rectangleButton[6].push_back(rec); // [23]
	rectangleButton[7].push_back(rec); // [23]

	tex = new Text(50, 255, 0, 0, ">", 347, 697);
	textButton[5].push_back(tex); // [22]
	textButton[6].push_back(tex); // [22]
	textButton[7].push_back(tex); // [22]

	rec = new Rectangles(275, 760, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [24]
	rectangleButton[6].push_back(rec); // [24]
	rectangleButton[7].push_back(rec); // [24]

	tex = new Text(25, 255, 0, 0, std::to_string(buff_3), 275, 760);
	textButton[5].push_back(tex); // [23]
	textButton[6].push_back(tex); // [23]
	textButton[7].push_back(tex); // [23]

	rec = new Rectangles(205, 760, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [25]
	rectangleButton[6].push_back(rec); // [25]
	rectangleButton[7].push_back(rec); // [25]

	tex = new Text(50, 255, 0, 0, "<", 207, 757);
	textButton[5].push_back(tex); // [24]
	textButton[6].push_back(tex); // [24]
	textButton[7].push_back(tex); // [24]

	rec = new Rectangles(345, 760, 50, 50, 90, 225, 120);
	rectangleButton[5].push_back(rec); // [26]
	rectangleButton[6].push_back(rec); // [26]
	rectangleButton[7].push_back(rec); // [26]

	tex = new Text(50, 255, 0, 0, ">", 347, 757);
	textButton[5].push_back(tex); // [25]
	textButton[6].push_back(tex); // [25]
	textButton[7].push_back(tex); // [25]


	tex = new Text(50, 255, 0, 0, "change\ncircle", 190, 80);
	textButton[6].push_back(tex); // [1]

	tex = new Text(50, 255, 0, 0, " change \npolygon", 190, 80);
	textButton[7].push_back(tex); // [1]

	rec = new Rectangles(185, 360, 30, 30, 90, 225, 120);
	rec->rectangle->rotate(45);
	rectangleButton[6].push_back(rec); // [7]
	rectangleButton[7].push_back(rec); // [7]

	tex = new Text(30, 255, 0, 0, "<", 187, 357);
	tex->text->rotate(45);
	textButton[6].push_back(tex); // [6]
	textButton[7].push_back(tex); // [6]

	rec = new Rectangles(185, 440, 30, 30, 90, 225, 120);
	rec->rectangle->rotate(45);
	rectangleButton[6].push_back(rec); // [8]
	rectangleButton[7].push_back(rec); // [8]

	tex = new Text(30, 255, 0, 0, "V", 258, 403);
	tex->text->rotate(225);
	textButton[6].push_back(tex); // [7]
	textButton[7].push_back(tex); // [7]

	rec = new Rectangles(265, 440, 30, 30, 90, 225, 120);
	rec->rectangle->rotate(45);
	rectangleButton[6].push_back(rec); // [9]
	rectangleButton[7].push_back(rec); // [9]

	tex = new Text(30, 255, 0, 0, "V", 187, 439);
	tex->text->rotate(45);
	textButton[6].push_back(tex); // [8]
	textButton[7].push_back(tex); // [8]

	rec = new Rectangles(265, 360, 30, 30, 90, 225, 120);
	rec->rectangle->rotate(45);
	rectangleButton[6].push_back(rec); // [10]
	rectangleButton[7].push_back(rec); // [10]

	tex = new Text(30, 255, 0, 0, ">", 270, 442);
	tex->text->rotate(45);
	textButton[6].push_back(tex); // [9]
	textButton[7].push_back(tex); // [9]


	rec = new Rectangles(385, 360, 30, 30, 90, 225, 120);
	rec->rectangle->rotate(45);
	rectangleButton[6].push_back(rec); // [11]
	rectangleButton[7].push_back(rec); // [11]

	tex = new Text(30, 255, 0, 0, "<", 387, 357);
	tex->text->rotate(45);
	textButton[6].push_back(tex); // [10]
	textButton[7].push_back(tex); // [10]

	rec = new Rectangles(385, 440, 30, 30, 90, 225, 120);
	rec->rectangle->rotate(45);
	rectangleButton[6].push_back(rec); // [12]
	rectangleButton[7].push_back(rec); // [12]

	tex = new Text(30, 255, 0, 0, "V", 458, 403);
	tex->text->rotate(225);
	textButton[6].push_back(tex); // [11]
	textButton[7].push_back(tex); // [11]

	rec = new Rectangles(465, 440, 30, 30, 90, 225, 120);
	rec->rectangle->rotate(45);
	rectangleButton[6].push_back(rec); // [13]
	rectangleButton[7].push_back(rec); // [13]

	tex = new Text(30, 255, 0, 0, "V", 387, 439);
	tex->text->rotate(45);
	textButton[6].push_back(tex); // [12]
	textButton[7].push_back(tex); // [12]

	rec = new Rectangles(465, 360, 30, 30, 90, 225, 120);
	rec->rectangle->rotate(45);
	rectangleButton[6].push_back(rec); // [14]
	rectangleButton[7].push_back(rec); // [14]

	tex = new Text(30, 255, 0, 0, ">", 470, 442);
	tex->text->rotate(45);
	textButton[6].push_back(tex); // [13]
	textButton[7].push_back(tex); // [13]

	tex = new Text(30, 255, 0, 0, " change \npolygon", 55, 195);
	textButton[4].push_back(tex); // [1]


	rec = new Rectangles(275, 820, 50, 50, 90, 225, 120);
	rectangleButton[7].push_back(rec);

	tex = new Text(25, 255, 0, 0, std::to_string(counter_1), 275, 820);
	textButton[7].push_back(tex);

	rec = new Rectangles(205, 820, 50, 50, 90, 225, 120);
	rectangleButton[7].push_back(rec); 

	tex = new Text(50, 255, 0, 0, "<", 207, 820);
	textButton[7].push_back(tex); 

	rec = new Rectangles(345, 820, 50, 50, 90, 225, 120); 
	rectangleButton[7].push_back(rec); 

	tex = new Text(50, 255, 0, 0, ">", 347, 820);
	textButton[7].push_back(tex); 

	while (window.isOpen()) {
		sf::Vector2i mousePoz = sf::Mouse::getPosition(window);

		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed)
				window.close();

			if (page == 0) {
				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[0][1]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 1;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (sglazivanie[0]->circle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 1;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (sglazivanie[1]->circle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 1;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[0][2]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else return 0;
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (sglazivanie[2]->circle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else return 0;
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (sglazivanie[3]->circle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else return 0;
						}


			}

			if (page == 1) {
				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[1][2]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 0;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[1][3]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 2;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[1][4]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 3;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[1][5]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 4;
								pressed = 0;
							}
						}
			}

			if (page == 2) {
				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[2][2]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 1;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonReleased)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[2][3]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								rec = new Rectangles();
								userRectangles.push_back(rec);
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonReleased)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[2][4]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								circl = new Circles();
								userCircles.push_back(circl);
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonReleased)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[2][5]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								mn = new Mn();
								userPolygons.push_back(mn);
								pressed = 0;
							}
						}
			}

			if (page == 3) {
				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[3][2]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 1;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonReleased)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[3][3]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								counter = 0;
								textButton[3][3]->setString(std::to_string(counter));
								textButton[3][3]->textSetString();
								if (deleteRectanglePressed == 0) {
									deleteRectanglePressed = 1;
									rectangleButton[3][3]->setColor_1(217);
									rectangleButton[3][3]->setColor_2(98);
									rectangleButton[3][3]->setColor_3(247);
									rectangleButton[3][3]->setColorOfRectangle();
									if (deleteCirclePressed == 1) {
										deleteCirclePressed = 0;
										rectangleButton[3][4]->setColor_1(90);
										rectangleButton[3][4]->setColor_2(225);
										rectangleButton[3][4]->setColor_3(120);
										rectangleButton[3][4]->setColorOfRectangle();
									}
									if (deletePolygonPressed == 1) {
										deletePolygonPressed = 0;
										rectangleButton[3][9]->setColor_1(90);
										rectangleButton[3][9]->setColor_2(225);
										rectangleButton[3][9]->setColor_3(120);
										rectangleButton[3][9]->setColorOfRectangle();
									}
								}
								else {
									deleteRectanglePressed = 0;
									rectangleButton[3][3]->setColor_1(90);
									rectangleButton[3][3]->setColor_2(225);
									rectangleButton[3][3]->setColor_3(120);
									rectangleButton[3][3]->setColorOfRectangle();
									
								}
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonReleased)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[3][4]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								counter = 0;
								textButton[3][3]->setString(std::to_string(counter));
								textButton[3][3]->textSetString();
								if (deleteCirclePressed == 0) {
									deleteCirclePressed = 1;
									rectangleButton[3][4]->setColor_1(217);
									rectangleButton[3][4]->setColor_2(98);
									rectangleButton[3][4]->setColor_3(247);
									rectangleButton[3][4]->setColorOfRectangle();
									if (deleteRectanglePressed == 1) {
										deleteRectanglePressed = 0;
										rectangleButton[3][3]->setColor_1(90);
										rectangleButton[3][3]->setColor_2(225);
										rectangleButton[3][3]->setColor_3(120);
										rectangleButton[3][3]->setColorOfRectangle();
									}
									if (deletePolygonPressed == 1) {
										deletePolygonPressed = 0;
										rectangleButton[3][9]->setColor_1(90);
										rectangleButton[3][9]->setColor_2(225);
										rectangleButton[3][9]->setColor_3(120);
										rectangleButton[3][9]->setColorOfRectangle();
									}
								}
								else {
									deleteCirclePressed = 0;
									rectangleButton[3][4]->setColor_1(90);
									rectangleButton[3][4]->setColor_2(225);
									rectangleButton[3][4]->setColor_3(120);
									rectangleButton[3][4]->setColorOfRectangle();

								}
								pressed = 0;
							}
						}
				
				if (event.type = sf::Event::MouseButtonReleased)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[3][6]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								if (counter > 0) {
									counter--;
									textButton[3][3]->setString(std::to_string(counter));
								}
								textButton[3][3]->textSetString();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonReleased)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[3][7]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								if (deleteRectanglePressed == 1) {
									if (userRectangles.size() == 0) {}
									else {
										if (counter < userRectangles.size() - 1) {
											counter++;
											textButton[3][3]->setString(std::to_string(counter));
											textButton[3][3]->textSetString();
										}
									}
								}
								if (deleteCirclePressed == 1) {
									if (userCircles.size() == 0) {}
									else {
										if (counter < userCircles.size() - 1) {
											counter++;
											textButton[3][3]->setString(std::to_string(counter));
											textButton[3][3]->textSetString();
										}
									}
								}
								if (deletePolygonPressed == 1) {
									if (userPolygons.size() == 0) {}
									else {
										if (counter < userPolygons.size() - 1) {
											counter++;
											textButton[3][3]->setString(std::to_string(counter));
											textButton[3][3]->textSetString();
										}
									}
								}
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonReleased)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[3][8]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								if (deleteCirclePressed == 1) {
									if (counter < userCircles.size()) {
										userCircles.erase(userCircles.begin() + counter);
										if (counter != 0) {
											counter--;
											textButton[3][3]->setString(std::to_string(counter));
											textButton[3][3]->textSetString();
										}
									}
								}
								if (deleteRectanglePressed == 1) {
									if (counter < userRectangles.size()) {
										userRectangles.erase(userRectangles.begin() + counter);
										if (counter != 0) {
											counter--;
											textButton[3][3]->setString(std::to_string(counter));
											textButton[3][3]->textSetString();
										}
									}
								}
								if (deletePolygonPressed == 1) {
									if (counter < userPolygons.size()) {
										userPolygons.erase(userPolygons.begin() + counter);
										if (counter != 0) {
											counter--;
											textButton[3][3]->setString(std::to_string(counter));
											textButton[3][3]->textSetString();
										}
									}
								}
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonReleased)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[3][9]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								counter = 0;
								textButton[3][3]->setString(std::to_string(counter));
								textButton[3][3]->textSetString();
								if (deletePolygonPressed == 0) {
									deletePolygonPressed = 1;
									rectangleButton[3][9]->setColor_1(217);
									rectangleButton[3][9]->setColor_2(98);
									rectangleButton[3][9]->setColor_3(247);
									rectangleButton[3][9]->setColorOfRectangle();
									if (deleteRectanglePressed == 1) {
										deleteRectanglePressed = 0;
										rectangleButton[3][3]->setColor_1(90);
										rectangleButton[3][3]->setColor_2(225);
										rectangleButton[3][3]->setColor_3(120);
										rectangleButton[3][3]->setColorOfRectangle();
									}
									if (deleteCirclePressed == 1) {
										deleteCirclePressed = 0;
										rectangleButton[3][4]->setColor_1(90);
										rectangleButton[3][4]->setColor_2(225);
										rectangleButton[3][4]->setColor_3(120);
										rectangleButton[3][4]->setColorOfRectangle();
									}
								}
								else {
									deletePolygonPressed = 0;
									rectangleButton[3][9]->setColor_1(90);
									rectangleButton[3][9]->setColor_2(225);
									rectangleButton[3][9]->setColor_3(120);
									rectangleButton[3][9]->setColorOfRectangle();

								}
								pressed = 0;
							}
						}
			}

			if (page == 4) {
				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[4][2]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 1;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed) 
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[4][3]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								if (userRectangles.size() > 0) {
									counter = 0;
									textButton[5][14]->setString(std::to_string(counter));
									textButton[5][14]->textSetString();
									page = 5;
									textButton[5][17]->setString(std::to_string(userRectangles[counter]->getColor_1()));
									textButton[5][17]->textSetString();
									textButton[5][20]->setString(std::to_string(userRectangles[counter]->getColor_2()));
									textButton[5][20]->textSetString();
									textButton[5][23]->setString(std::to_string(userRectangles[counter]->getColor_3()));
									textButton[5][23]->textSetString();
								}
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[4][4]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								if (userCircles.size() > 0) {
									counter = 0;
									textButton[6][5]->setString(std::to_string(counter));
									textButton[6][5]->textSetString();
									page = 6;
									textButton[6][8]->setString(std::to_string(userCircles[counter]->getColor_1()));
									textButton[6][8]->textSetString();
									textButton[6][11]->setString(std::to_string(userCircles[counter]->getColor_2()));
									textButton[6][11]->textSetString();
									textButton[6][14]->setString(std::to_string(userCircles[counter]->getColor_3()));
									textButton[6][14]->textSetString();
								}
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[4][5]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								if (userPolygons.size() > 0) {
									counter = 0;
									textButton[7][5]->setString(std::to_string(counter));
									textButton[7][5]->textSetString();
									page = 7;
									textButton[7][8]->setString(std::to_string(userPolygons[counter]->getColor_1()));
									textButton[7][8]->textSetString();
									textButton[7][11]->setString(std::to_string(userPolygons[counter]->getColor_2()));
									textButton[7][11]->textSetString();
									textButton[7][14]->setString(std::to_string(userPolygons[counter]->getColor_3()));
									textButton[7][14]->textSetString();

									counter_1 = userPolygons[counter]->ygol;
									textButton[7][26]->setString(std::to_string(userPolygons[counter]->ygol));
									textButton[7][26]->textSetString();
								}
								pressed = 0;
							}
						}
			}

			if (page == 5) {
				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][2]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 4;
								counter = 0;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][16]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								if (counter > 0) {
									counter--;
									textButton[5][14]->setString(std::to_string(counter));
									textButton[5][14]->textSetString();

									textButton[5][17]->setString(std::to_string(userRectangles[counter]->getColor_1()));
									textButton[5][17]->textSetString();
									textButton[5][20]->setString(std::to_string(userRectangles[counter]->getColor_2()));
									textButton[5][20]->textSetString();
									textButton[5][23]->setString(std::to_string(userRectangles[counter]->getColor_3()));
									textButton[5][23]->textSetString();
								}
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][17]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								if (counter < userRectangles.size() - 1) {
									counter++;
									textButton[5][14]->setString(std::to_string(counter));
									textButton[5][14]->textSetString();

									textButton[5][17]->setString(std::to_string(userRectangles[counter]->getColor_1()));
									textButton[5][17]->textSetString();
									textButton[5][20]->setString(std::to_string(userRectangles[counter]->getColor_2()));
									textButton[5][20]->textSetString();
									textButton[5][23]->setString(std::to_string(userRectangles[counter]->getColor_3()));
									textButton[5][23]->textSetString();
								}
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][3]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getX();
								if (buff_1 > 600) {
									userRectangles[counter]->setX(buff_1 - 14);
								}
								userRectangles[counter]->setPositionOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][4]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getY();
								if (buff_1 > 100) {
									userRectangles[counter]->setY(buff_1 - 14);
								}
								userRectangles[counter]->setPositionOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][5]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getY();
								buff_2 = userRectangles[counter]->getB();
								if (buff_1 + buff_2 < 800) {
									userRectangles[counter]->setY(buff_1 + 14);
								}
								userRectangles[counter]->setPositionOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][6]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getX();
								buff_2 = userRectangles[counter]->getA();
								if (buff_1 + buff_2 < 1300) {
									userRectangles[counter]->setX(buff_1 + 14);
								}
								userRectangles[counter]->setPositionOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][7]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getX();
								buff_2 = userRectangles[counter]->getA();
								if (buff_1 > 600) {
									userRectangles[counter]->setX(buff_1 - 14);
									userRectangles[counter]->setA(buff_2 + 14);
								}
								userRectangles[counter]->setPositionOfRectangle();
								userRectangles[counter]->setSizeOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][8]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getY();
								buff_2 = userRectangles[counter]->getB();
								if (buff_1 > 100) {
									userRectangles[counter]->setY(buff_1 - 14);
									userRectangles[counter]->setB(buff_2 + 14);
								}
								userRectangles[counter]->setPositionOfRectangle();
								userRectangles[counter]->setSizeOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][9]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getY();
								buff_2 = userRectangles[counter]->getB();
								if (buff_1 + buff_2 < 800) {
									userRectangles[counter]->setB(buff_2 + 14);
								}
								userRectangles[counter]->setSizeOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][10]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getX();
								buff_2 = userRectangles[counter]->getA();
								if (buff_1 + buff_2 < 1300) {
									userRectangles[counter]->setA(buff_2 + 14);
								}
								userRectangles[counter]->setSizeOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][11]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getX();
								buff_2 = userRectangles[counter]->getA();
								if (buff_2 > 14) {
									userRectangles[counter]->setA(buff_2 - 14);
								}
								userRectangles[counter]->setSizeOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][12]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getY();
								buff_2 = userRectangles[counter]->getB();
								if (buff_2 > 14) {
									userRectangles[counter]->setY(buff_1 + 14);
									userRectangles[counter]->setB(buff_2 - 14);
								}
								userRectangles[counter]->setSizeOfRectangle();
								userRectangles[counter]->setPositionOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][13]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_2 = userRectangles[counter]->getB();
								if (buff_2 > 14) {
									userRectangles[counter]->setB(buff_2 - 14);
								}
								userRectangles[counter]->setSizeOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][14]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getX();
								buff_2 = userRectangles[counter]->getA();
								if (buff_2 > 14) {
									userRectangles[counter]->setX(buff_1 + 14);
									userRectangles[counter]->setA(buff_2 - 14);
								}
								userRectangles[counter]->setSizeOfRectangle();
								userRectangles[counter]->setPositionOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][19]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getColor_1();
								if (buff_1 > 0) {
									buff_1 -= 2;
									textButton[5][17]->setString(std::to_string(buff_1));
									userRectangles[counter]->setColor_1(buff_1);
								}
								textButton[5][17]->textSetString();
								userRectangles[counter]->setColorOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][20]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getColor_1();
								if (buff_1 < 255) { 
									buff_1 += 2;
									textButton[5][17]->setString(std::to_string(buff_1));
									userRectangles[counter]->setColor_1(buff_1);
							    }
								textButton[5][17]->textSetString();
								userRectangles[counter]->setColorOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][22]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getColor_2();
								if (buff_1 > 0) {
									buff_1 -= 2;
									textButton[5][20]->setString(std::to_string(buff_1));
									userRectangles[counter]->setColor_2(buff_1);
								}
								textButton[5][20]->textSetString();
								userRectangles[counter]->setColorOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][23]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getColor_2();
								if (buff_1 < 255) {
									buff_1 += 2;
									textButton[5][20]->setString(std::to_string(buff_1));
									userRectangles[counter]->setColor_2(buff_1);
								}
								textButton[5][20]->textSetString();
								userRectangles[counter]->setColorOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][25]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getColor_3();
								if (buff_1 > 0) {
									buff_1 -= 2;
									textButton[5][23]->setString(std::to_string(buff_1));
									userRectangles[counter]->setColor_3(buff_1);
								}
								textButton[5][23]->textSetString();
								userRectangles[counter]->setColorOfRectangle();
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[5][26]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userRectangles[counter]->getColor_3();
								if (buff_1 < 255) {
									buff_1 += 2;
									textButton[5][23]->setString(std::to_string(buff_1));
									userRectangles[counter]->setColor_3(buff_1);
								}
								textButton[5][23]->textSetString();
								userRectangles[counter]->setColorOfRectangle();
								pressed = 0;
							}
						}
			}

			if (page == 6) {
				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[6][2]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 4;
								counter = 0;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[6][3]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userCircles[counter]->getX();
								if (buff_1 > 600) {
									userCircles[counter]->setX(buff_1 - 14);
								}
								userCircles[counter]->setPositionOfCircle();
								pressed = 0;
							}
						}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][4]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getY();
							if (buff_1 > 100) {
								userCircles[counter]->setY(buff_1 - 14);
							}
							userCircles[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][5]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getY();
							buff_2 = 2 * userCircles[counter]->getRadius();
							if (buff_1 + buff_2 < 800) {
								userCircles[counter]->setY(buff_1 + 14);
							}
							userCircles[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][6]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getX();
							buff_2 = 2 * userCircles[counter]->getRadius();
							if (buff_1 + buff_2 < 1300) {
								userCircles[counter]->setX(buff_1 + 14);
							}
							userCircles[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][8]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							if (counter > 0) {
								counter--;
								textButton[6][5]->setString(std::to_string(counter));
								textButton[6][5]->textSetString();
								textButton[6][8]->setString(std::to_string(userCircles[counter]->getColor_1()));
								textButton[6][8]->textSetString();
								textButton[6][11]->setString(std::to_string(userCircles[counter]->getColor_2()));
								textButton[6][11]->textSetString();
								textButton[6][14]->setString(std::to_string(userCircles[counter]->getColor_3()));
								textButton[6][14]->textSetString();
							}
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][9]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							if (counter < userCircles.size() - 1) {
								counter++;
								textButton[6][5]->setString(std::to_string(counter));
								textButton[6][5]->textSetString();
								textButton[6][8]->setString(std::to_string(userCircles[counter]->getColor_1()));
								textButton[6][8]->textSetString();
								textButton[6][11]->setString(std::to_string(userCircles[counter]->getColor_2()));
								textButton[6][11]->textSetString();
								textButton[6][14]->setString(std::to_string(userCircles[counter]->getColor_3()));
								textButton[6][14]->textSetString();
							}
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][11]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getColor_1();
							if (buff_1 > 2) buff_1 -= 2;
							textButton[6][8]->setString(std::to_string(buff_1));
							textButton[6][8]->textSetString();
							userCircles[counter]->setColor_1(buff_1);
							userCircles[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][12]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getColor_1();
							if (buff_1 < 253) buff_1 += 2;
							textButton[6][8]->setString(std::to_string(buff_1));
							textButton[6][8]->textSetString();
							userCircles[counter]->setColor_1(buff_1);
							userCircles[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][14]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getColor_2();
							if (buff_1 > 2) buff_1 -= 2;
							textButton[6][11]->setString(std::to_string(buff_1));
							textButton[6][11]->textSetString();
							userCircles[counter]->setColor_2(buff_1);
							userCircles[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][15]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getColor_2();
							if (buff_1 < 253) buff_1 += 2;
							textButton[6][11]->setString(std::to_string(buff_1));
							textButton[6][11]->textSetString();
							userCircles[counter]->setColor_2(buff_1);
							userCircles[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][17]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getColor_3();
							if (buff_1 > 2) buff_1 -= 2;
							textButton[6][14]->setString(std::to_string(buff_1));
							textButton[6][14]->textSetString();
							userCircles[counter]->setColor_3(buff_1);
							userCircles[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][18]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getColor_3();
							if (buff_1 < 253) buff_1 += 2;
							textButton[6][14]->setString(std::to_string(buff_1));
							textButton[6][14]->textSetString();
							userCircles[counter]->setColor_3(buff_1);
							userCircles[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][19]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getRadius();
							buff_2 = userCircles[counter]->getX();
							buff_3 = userCircles[counter]->getY();
							if (buff_2 > 600 && buff_3 > 100) {
								if (buff_1 < 154) {
									buff_1 += 7;
									buff_2 -= 14;
									buff_3 -= 14;
								}
							}
							userCircles[counter]->setRadius(buff_1);
							userCircles[counter]->setX(buff_2);
							userCircles[counter]->setY(buff_3);
							userCircles[counter]->setPositionOfCircle();
							userCircles[counter]->setRadiusOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][20]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getRadius();
							buff_2 = userCircles[counter]->getX();
							if (buff_2 > 600) {
								if (buff_1 < 154) {
									buff_1 += 7;
									buff_2 -= 14;
								}
							}
							userCircles[counter]->setRadius(buff_1);
							userCircles[counter]->setX(buff_2);
							userCircles[counter]->setPositionOfCircle();
							userCircles[counter]->setRadiusOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][21]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getRadius();
							buff_2 = userCircles[counter]->getY();
							if (buff_2 + 2 * buff_1 < 700) {
								if (buff_1 < 154) {
									buff_1 += 7;
								}
							}
							userCircles[counter]->setRadius(buff_1);
							userCircles[counter]->setRadiusOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][22]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getRadius();
							buff_2 = userCircles[counter]->getY();
							if (buff_2 > 100) {
								if (buff_1 < 154) {
									buff_1 += 7;
									buff_2 -= 14;
								}
							}
							userCircles[counter]->setRadius(buff_1);
							userCircles[counter]->setY(buff_2);
							userCircles[counter]->setRadiusOfCircle();
							userCircles[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][23]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getRadius();
							buff_2 = userCircles[counter]->getX();
							buff_3 = userCircles[counter]->getY();
							if (buff_1 > 14) {
								buff_1 -= 7;
								buff_2 += 14;
								buff_3 += 14;
							}
							userCircles[counter]->setRadius(buff_1);
							userCircles[counter]->setX(buff_2);
							userCircles[counter]->setY(buff_3);
							userCircles[counter]->setRadiusOfCircle();
							userCircles[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][24]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getRadius();
							buff_2 = userCircles[counter]->getX();
							if (buff_1 > 14) {
								buff_1 -= 7;
								buff_2 += 14;
							}
							userCircles[counter]->setRadius(buff_1);
							userCircles[counter]->setX(buff_2);
							userCircles[counter]->setRadiusOfCircle();
							userCircles[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][25]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getRadius();
							if (buff_1 > 14) buff_1 -= 7;
							userCircles[counter]->setRadius(buff_1);
							userCircles[counter]->setRadiusOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[6][26]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userCircles[counter]->getRadius();
							buff_2 = userCircles[counter]->getY();
							if (buff_1 > 14) {
								buff_1 -= 7;
								buff_2 += 14;
							}
							userCircles[counter]->setRadius(buff_1);
							userCircles[counter]->setY(buff_2);
							userCircles[counter]->setRadiusOfCircle();
							userCircles[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}
			}

			if (page == 7) {
				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[7][2]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								page = 4;
								counter = 0;
								pressed = 0;
							}
						}

				if (event.type = sf::Event::MouseButtonPressed)
					if (event.key.code == sf::Mouse::Left)
						if (rectangleButton[7][3]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
							if (pressed == 0) {
								pressed = 1;
							}
							else {
								buff_1 = userPolygons[counter]->getX();
								if (buff_1 > 600) {
									userPolygons[counter]->setX(buff_1 - 14);
								}
								userPolygons[counter]->setPositionOfCircle();
								pressed = 0;
							}
						}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][4]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getY();
							if (buff_1 > 100) {
								userPolygons[counter]->setY(buff_1 - 14);
							}
							userPolygons[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][5]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getY();
							buff_2 = 2 * userPolygons[counter]->getRadius();
							if (buff_1 + buff_2 < 800) {
								userPolygons[counter]->setY(buff_1 + 14);
							}
							userPolygons[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][6]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getX();
							buff_2 = 2 * userPolygons[counter]->getRadius();
							if (buff_1 + buff_2 < 1300) {
								userPolygons[counter]->setX(buff_1 + 14);
							}
							userPolygons[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][8]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							if (counter > 0) {
								counter--;
								textButton[7][5]->setString(std::to_string(counter));
								textButton[7][5]->textSetString();
								textButton[7][8]->setString(std::to_string(userPolygons[counter]->getColor_1()));
								textButton[7][8]->textSetString();
								textButton[7][11]->setString(std::to_string(userPolygons[counter]->getColor_2()));
								textButton[7][11]->textSetString();
								textButton[7][14]->setString(std::to_string(userPolygons[counter]->getColor_3()));
								textButton[7][14]->textSetString();
								counter_1 = userPolygons[counter]->ygol;
								textButton[7][26]->setString(std::to_string(userPolygons[counter]->ygol));
								textButton[7][26]->textSetString();
							}
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][9]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							if (counter < userPolygons.size() - 1) {
								counter++;
								textButton[7][5]->setString(std::to_string(counter));
								textButton[7][5]->textSetString();
								textButton[7][8]->setString(std::to_string(userPolygons[counter]->getColor_1()));
								textButton[7][8]->textSetString();
								textButton[7][11]->setString(std::to_string(userPolygons[counter]->getColor_2()));
								textButton[7][11]->textSetString();
								textButton[7][14]->setString(std::to_string(userPolygons[counter]->getColor_3()));
								textButton[7][14]->textSetString();
								counter_1 = userPolygons[counter]->ygol;
								textButton[7][26]->setString(std::to_string(userPolygons[counter]->ygol));
								textButton[7][26]->textSetString();
							}
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][11]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getColor_1();
							if (buff_1 > 2) buff_1 -= 2;
							textButton[7][8]->setString(std::to_string(buff_1));
							textButton[7][8]->textSetString();
							userPolygons[counter]->setColor_1(buff_1);
							userPolygons[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][12]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getColor_1();
							if (buff_1 < 253) buff_1 += 2;
							textButton[7][8]->setString(std::to_string(buff_1));
							textButton[7][8]->textSetString();
							userPolygons[counter]->setColor_1(buff_1);
							userPolygons[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][14]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getColor_2();
							if (buff_1 > 2) buff_1 -= 2;
							textButton[7][11]->setString(std::to_string(buff_1));
							textButton[7][11]->textSetString();
							userPolygons[counter]->setColor_2(buff_1);
							userPolygons[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][15]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getColor_2();
							if (buff_1 < 253) buff_1 += 2;
							textButton[7][11]->setString(std::to_string(buff_1));
							textButton[7][11]->textSetString();
							userPolygons[counter]->setColor_2(buff_1);
							userPolygons[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][17]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getColor_3();
							if (buff_1 > 2) buff_1 -= 2;
							textButton[7][14]->setString(std::to_string(buff_1));
							textButton[7][14]->textSetString();
							userPolygons[counter]->setColor_3(buff_1);
							userPolygons[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][18]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getColor_3();
							if (buff_1 < 253) buff_1 += 2;
							textButton[7][14]->setString(std::to_string(buff_1));
							textButton[7][14]->textSetString();
							userPolygons[counter]->setColor_3(buff_1);
							userPolygons[counter]->setColorOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][19]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getRadius();
							buff_2 = userPolygons[counter]->getX();
							buff_3 = userPolygons[counter]->getY();
							if (buff_2 > 700 && buff_3 > 100) {
								if (buff_1 < 154) {
									buff_1 += 7;
									buff_2 -= 14;
									buff_3 -= 14;
								}
							}
							userPolygons[counter]->setRadius(buff_1);
							userPolygons[counter]->setX(buff_2);
							userPolygons[counter]->setY(buff_3);
							userPolygons[counter]->setPositionOfCircle();
							userPolygons[counter]->setRadiusOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][20]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getRadius();
							buff_2 = userPolygons[counter]->getX();
							if (buff_2 > 700) {
								if (buff_1 < 154) {
									buff_1 += 7;
									buff_2 -= 14;
								}
							}
							userPolygons[counter]->setRadius(buff_1);
							userPolygons[counter]->setX(buff_2);
							userPolygons[counter]->setPositionOfCircle();
							userPolygons[counter]->setRadiusOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][21]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getRadius();
							buff_2 = userPolygons[counter]->getY();
							if (buff_2 + 2 * buff_1 < 700) {
								if (buff_1 < 154) {
									buff_1 += 7;
								}
							}
							userPolygons[counter]->setRadius(buff_1);
							userPolygons[counter]->setRadiusOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][22]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getRadius();
							buff_2 = userPolygons[counter]->getY();
							if (buff_2 > 100) {
								if (buff_1 < 154) {
									buff_1 += 7;
									buff_2 -= 14;
								}
							}
							userPolygons[counter]->setRadius(buff_1);
							userPolygons[counter]->setY(buff_2);
							userPolygons[counter]->setRadiusOfCircle();
							userPolygons[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][23]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getRadius();
							buff_2 = userPolygons[counter]->getX();
							buff_3 = userPolygons[counter]->getY();
							if (buff_1 > 14) {
								buff_1 -= 7;
								buff_2 += 14;
								buff_3 += 14;
							}
							userPolygons[counter]->setRadius(buff_1);
							userPolygons[counter]->setX(buff_2);
							userPolygons[counter]->setY(buff_3);
							userPolygons[counter]->setRadiusOfCircle();
							userPolygons[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][24]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getRadius();
							buff_2 = userPolygons[counter]->getX();
							if (buff_1 > 14) {
								buff_1 -= 7;
								buff_2 += 14;
							}
							userPolygons[counter]->setRadius(buff_1);
							userPolygons[counter]->setX(buff_2);
							userPolygons[counter]->setRadiusOfCircle();
							userPolygons[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][25]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getRadius();
							if (buff_1 > 14) buff_1 -= 7;
							userPolygons[counter]->setRadius(buff_1);
							userPolygons[counter]->setRadiusOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][26]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							buff_1 = userPolygons[counter]->getRadius();
							buff_2 = userPolygons[counter]->getY();
							if (buff_1 > 14) {
								buff_1 -= 7;
								buff_2 += 14;
							}
							userPolygons[counter]->setRadius(buff_1);
							userPolygons[counter]->setY(buff_2);
							userPolygons[counter]->setRadiusOfCircle();
							userPolygons[counter]->setPositionOfCircle();
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][28]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							if (counter_1 != 3) {
								counter_1--;
								textButton[7][26]->setString(std::to_string(userPolygons[counter]->ygol - 1));
								textButton[7][26]->textSetString();
								userPolygons[counter]->ygol--;
								userPolygons[counter]->changeYgols();
								userPolygons[counter]->setPositionOfCircle();
								userPolygons[counter]->setColorOfCircle();
							}
							pressed = 0;
						}
					}

				if (event.key.code == sf::Mouse::Left)
					if (rectangleButton[7][29]->rectangle->getGlobalBounds().contains(mousePoz.x, mousePoz.y)) {
						if (pressed == 0) {
							pressed = 1;
						}
						else {
							if (counter_1 != 10) {
								counter_1++;
								textButton[7][26]->setString(std::to_string(userPolygons[counter]->ygol + 1));
								textButton[7][26]->textSetString();
								userPolygons[counter]->ygol++;
								userPolygons[counter]->changeYgols();
								userPolygons[counter]->setPositionOfCircle();
								userPolygons[counter]->setColorOfCircle();
							}
							pressed = 0;
						}
					}
		}
	}

        window.clear();
		
		for (size_t i = 0; i < rectangleButton[page].size(); i++) {
			if (page == 1) {
				if (i < 4) window.draw(*rectangleButton[page][i]->rectangle);
				if (i >= 4 && (userCircles.size() > 0 || userRectangles.size() > 0 || userPolygons.size() > 0)) window.draw(*rectangleButton[page][i]->rectangle);
				else continue;
			}
			else window.draw(*rectangleButton[page][i]->rectangle);
		}
		if (page == 0) {
			for (size_t i = 0; i < sglazivanie.size(); i++)
			{
				window.draw(*sglazivanie[i]->circle);
			}
		}
		for (size_t i = 0; i < textButton[page].size(); i++)
		{
			if (page == 1) {
				if (i < 2) window.draw(*textButton[page][i]->text);
				if (i >= 2 && (userCircles.size() > 0 || userRectangles.size() > 0 || userPolygons.size() > 0)) window.draw(*textButton[page][i]->text);
				else continue;
			}
			else window.draw(*textButton[page][i]->text);
		}
		if (page != 0) {
			for (size_t i = 0; i < userCircles.size(); i++)
			{
				window.draw(*userCircles[i]->circle);
			}
			for (size_t i = 0; i < userRectangles.size(); i++)
			{
				window.draw(*userRectangles[i]->rectangle);
			}
			for (size_t i = 0; i < userPolygons.size(); i++)
			{
				window.draw(*userPolygons[i]->mn);
			}
		}
		window.display();
	}

	return 0;
}