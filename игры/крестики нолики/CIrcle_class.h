#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#pragma once

class Circles {
public:
	sf::CircleShape* circle;

	int x;
	int y;

	int radius;

	int color_1;
	int color_2;
	int color_3;

	Circles();

	Circles(int x, int y, int radius, int color_1, int color_2, int color_3);

	int getColor_1();
	int getColor_2();
	int getColor_3();

	void setColor_1(int color_1);
	void setColor_2(int color_2);
	void setColor_3(int color_3);

	int getX();
	int getY();
	int getRadius();

	void setX(int x);
	void setY(int y);
	void setRadius(int radius);

	void setColorOfCircle();
	void setPositionOfCircle();
	void setRadiusOfCircle();
};