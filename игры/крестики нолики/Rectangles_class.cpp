#include "Rectangles_class.h"

Rectangles::Rectangles() {
	rectangle = new sf::RectangleShape();
	this->setColor_1((rand() % 10000) % 256);
	this->setColor_2((rand() % 10000) % 256);
	this->setColor_3((rand() % 10000) % 256);
	this->setColorOfRectangle();

	this->setA(28 + 14 * (rand() % 8));
	this->setB(28 + 14 * (rand() % 8));
	this->setSizeOfRectangle();

	int buff;
	while (true)
	{
		buff = 14 * ((rand() % 10000) % 51);
		if (buff + this->a > 700) continue;
		else {
			this->setX(600 + buff);
			break;
		}
		buff = 0;
	}
	while (true)
	{
		buff = 14 * ((rand() % 10000) % 51);
		if (buff + this->b > 700) continue;
		else {
			this->setY(100 + buff);
			break;
		}
		buff = 0;
	}
	this->setPositionOfRectangle();
}

Rectangles::Rectangles(int x, int y, float a, float b, int color_1, int color_2, int color_3) {
	rectangle = new sf::RectangleShape();
	this->setColor_1(color_1);
	this->setColor_2(color_2);
	this->setColor_3(color_3);
	this->setColorOfRectangle();

	this->setA(a);
	this->setB(b);
	this->setSizeOfRectangle();

	this->setX(x);
	this->setY(y);
	this->setPositionOfRectangle();
}

void Rectangles::setColor_1(int color_1) {
	this->color_1 = color_1;
}
void Rectangles::setColor_2(int color_2) {
	this->color_2 = color_2;
}
void Rectangles::setColor_3(int color_3) {
	this->color_3 = color_3;
}

int Rectangles::getColor_1() {
	return this->color_1;
}
int Rectangles::getColor_2() {
	return this->color_2;
}
int Rectangles::getColor_3() {
	return this->color_3;
}

void Rectangles::setA(float a) {
	this->a = a;
}
void Rectangles::setB(float b) {
	this->b = b;
}
int Rectangles::getA() {
	return this->a;
}
int Rectangles::getB() {
	return this->b;
}

int Rectangles::getX() {
	return this->x;
}
int Rectangles::getY() {
	return this->y;
}
void Rectangles::setX(int x) {
	this->x = x;
}
void Rectangles::setY(int y) {
	this->y = y;
}

void Rectangles::setColorOfRectangle() {
	rectangle->setFillColor(sf::Color(this->color_1, this->color_2, this->color_3));
}
void Rectangles::setPositionOfRectangle() {
	rectangle->setPosition(this->x, this->y);
}
void Rectangles::setSizeOfRectangle() {
	rectangle->setSize(sf::Vector2f(this->a, this->b));
}