#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;
using namespace std;

class Card
{
public:
	string Color;
	string Value;
	bool IsSideways;
	bool IsFlipped;

public:
	Card();
	Card(string _color, string _value);
};