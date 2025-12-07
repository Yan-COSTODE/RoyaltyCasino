#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class InputManager
{
public:
	InputManager() {}
	~InputManager() {}

	bool IsSpriteClicked(Sprite _object, Mouse::Button _button, RenderWindow& _window);
	bool IsSpriteHovered(Sprite _object, RenderWindow& _window);
	Vector2i GetMousePosition(RenderWindow& _window);
};