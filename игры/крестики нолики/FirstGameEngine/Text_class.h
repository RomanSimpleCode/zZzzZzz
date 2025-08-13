#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#pragma once

class Text {
private:
	sf::Font m_font;
public:
	sf::Text* text;
	std::string string;

	int x;
	int y;

	int size;

	int color_1;
	int color_2;
	int color_3;

	Text(int size, int color_1, int color_2, int color_3, std::string string, int x, int y);

	int getSize();
	void setSize(int size);
	void textSetSize();

	int getColor_1();
	int getColor_2();
	int getColor_3();
	void setColor_1(int color_1);
	void setColor_2(int color_2);
	void setColor_3(int color_3);
	void textSetColor();

	std::string getString();
	void setString(std::string string);
	void textSetString();

	int getX();
	int getY();
	void setX(int x);
	void setY(int y);
	void textSetPosition();

	void textSetFont();
};