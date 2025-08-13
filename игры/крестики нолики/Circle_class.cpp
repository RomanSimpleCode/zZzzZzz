#include "Circle_class.h"

Circles::Circles() {
	circle = new sf::CircleShape();
	this->setColor_1(rand() % 256);
	this->setColor_2(rand() % 256);
	this->setColor_3(rand() % 256);
	this->setColorOfCircle();

	this->setRadius(28 + 14 * (rand() % 8));
	this->setRadiusOfCircle();

	int buff;
	while (true)
	{
		buff = 14 * (rand() % 51);
		if (buff + 2 * (this->radius) > 700) {
			continue;
		}
		else {
			this->setX(600 + buff);
			break;
		}
		buff = 0;
	}
	while (true)
	{
		buff = 14 * (rand() % 51);
		if (buff + 2 * (this->radius) > 700) {
			continue;
		}
		else {
			this->setY(100 + buff);
			break;
		}
		buff = 0;
	}
	this->setPositionOfCircle();
}

Circles::Circles(int x, int y, int radius, int color_1, int color_2, int color_3) {
	circle = new sf::CircleShape();
	this->setColor_1(color_1);
	this->setColor_2(color_2);
	this->setColor_3(color_3);
	this->setColorOfCircle();

	this->setRadius(radius);
	this->setRadiusOfCircle();

	this->setX(x);
	this->setY(y);
	this->setPositionOfCircle();
}

void Circles::setColor_1(int color_1) {
	this->color_1 = color_1;
}
void Circles::setColor_2(int color_2) {
	this->color_2 = color_2;
}
void Circles::setColor_3(int color_3) {
	this->color_3 = color_3;
}

int Circles::getColor_1() {
	return this->color_1;
}
int Circles::getColor_2() {
	return this->color_2;
}
int Circles::getColor_3() {
	return this->color_3;
}

void Circles::setRadius(int radius) {
	this->radius = radius;
}
int Circles::getRadius() {
	return this->radius;
}

int Circles::getX() {
	return this->x;
}
int Circles::getY() {
	return this->y;
}
void Circles::setX(int x) {
	this->x = x;
}
void Circles::setY(int y) {
	this->y = y;
}

void Circles::setColorOfCircle() {
	circle->setFillColor(sf::Color(this->color_1, this->color_2, this->color_3));
}
void Circles::setPositionOfCircle() {
	circle->setPosition(this->x, this->y);
}
void Circles::setRadiusOfCircle() {
	circle->setRadius(radius);
}