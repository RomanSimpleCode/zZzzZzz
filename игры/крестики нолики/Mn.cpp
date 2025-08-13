#include "Mn.h"

Mn::Mn() {
	this->setRadius(28 + 14 * (rand() % 8));
	this->ygol = 3 + (rand() % 8);

	mn = new sf::CircleShape(radius, ygol);
	this->setColor_1(rand() % 256);
	this->setColor_2(rand() % 256);
	this->setColor_3(rand() % 256);
	this->setColorOfCircle();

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

void Mn::setColor_1(int color_1) {
	this->color_1 = color_1;
}
void Mn::setColor_2(int color_2) {
	this->color_2 = color_2;
}
void Mn::setColor_3(int color_3) {
	this->color_3 = color_3;
}

int Mn::getColor_1() {
	return this->color_1;
}
int Mn::getColor_2() {
	return this->color_2;
}
int Mn::getColor_3() {
	return this->color_3;
}

void Mn::setRadius(int radius) {
	this->radius = radius;
}
int Mn::getRadius() {
	return this->radius;
}

int Mn::getX() {
	return this->x;
}
int Mn::getY() {
	return this->y;
}
void Mn::setX(int x) {
	this->x = x;
}
void Mn::setY(int y) {
	this->y = y;
}

void Mn::setColorOfCircle() {
	mn->setFillColor(sf::Color(this->color_1, this->color_2, this->color_3));
}
void Mn::setPositionOfCircle() {
	mn->setPosition(this->x, this->y);
}
void Mn::setRadiusOfCircle() {
    mn->setRadius(radius);
}

void Mn::setYgol(int ygol) {
	this->ygol = ygol;
}
void Mn::changeYgols() {
	mn->~CircleShape();
	mn = new sf::CircleShape(radius, this->ygol);
}