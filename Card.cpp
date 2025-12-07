#include "Card.hpp"

Card::Card()
{
	Color = "";
	Value = "";
	IsSideways = false;
	IsFlipped = false;
}

Card::Card(string _color, string _value)
{
	Color = _color;
	Value = _value;
	IsSideways = false;
	IsFlipped = false;
}
