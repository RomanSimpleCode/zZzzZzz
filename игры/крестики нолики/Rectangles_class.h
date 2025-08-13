#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#pragma once

class Rectangles {
public:
	sf::RectangleShape* rectangle;

	int x;
	int y;

	float a;
	float b;

	int color_1;
	int color_2;
	int color_3;

	Rectangles();

	Rectangles(int x, int y, float a, float b, int color_1, int color_2, int color_3);

	int getColor_1();
	int getColor_2();
	int getColor_3();

	void setColor_1(int color_1);
	void setColor_2(int color_2);
	void setColor_3(int color_3);

	int getX();
	int getY();
	int getA();
	int getB();

	void setX(int x);
	void setY(int y);
	void setA(float a);
	void setB(float b);

	void setColorOfRectangle();
	void setPositionOfRectangle();
	void setSizeOfRectangle();
};
