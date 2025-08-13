#include "Text_class.h"

Text::Text(int size, int color_1, int color_2, int color_3, std::string string, int x, int y) {
	text = new sf::Text();

	this->setSize(size);
	this->textSetSize();

	this->setColor_1(color_1);
	this->setColor_2(color_2);
	this->setColor_3(color_3);
	this->textSetColor();

	this->setX(x);
	this->setY(y);
	this->textSetPosition();

	this->setString(string);
	this->textSetString();
	this->textSetFont();
}


int Text::getSize() {
	return this->size;
}
void Text::setSize(int size) {
	this->size = size;
}
void Text::textSetSize() {
	this->text->setCharacterSize(size);
}


int Text::getColor_1() {
	return this->color_1;
}
int Text::getColor_2() {
	return this->color_2;
}
int Text::getColor_3() {
	return this->color_3;
}
void Text::setColor_1(int color_1) {
	this->color_1 = color_1;
}
void Text::setColor_2(int color_2) {
	this->color_2 = color_2;
}
void Text::setColor_3(int color_3) {
	this->color_3 = color_3;
}
void Text::textSetColor() {
	this->text->setFillColor(sf::Color(color_1, color_2, color_3));
}


std::string Text::getString() {
	return this->string;
}
void Text::setString(std::string string) {
	this->string = string;
}
void Text::textSetString() {
	this->text->setString(string);
}


int Text::getX() {
	return this->x;
}
int Text::getY() {
	return this->y;
}
void Text::setX(int x) {
	this->x = x;
}
void Text::setY(int y) {
	this->y = y;
}
void Text::textSetPosition() {
	text->setPosition(x, y);
}



void Text::textSetFont() {
	m_font.loadFromFile("C:/Users/speci/Desktop/SFML/BungeeSpice-Regular.ttf");
	text->setFont(m_font);
}