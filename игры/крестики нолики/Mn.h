#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#pragma once

class Mn {
public: 
	sf::CircleShape* mn;

	int x;
	int y;

	int radius;
	int ygol;

	int color_1;
	int color_2;
	int color_3;

	Mn();

	void setYgol(int ygol);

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

	void changeYgols();
};