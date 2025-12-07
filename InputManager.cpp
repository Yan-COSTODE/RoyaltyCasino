#include "InputManager.hpp"

bool InputManager::IsSpriteClicked(Sprite _object, Mouse::Button _button, RenderWindow& _window)
{
	if (Mouse::isButtonPressed(_button))
		return IsSpriteHovered(_object, _window);

	return false;
}

bool InputManager::IsSpriteHovered(Sprite _object, RenderWindow& _window)
{
	IntRect _rect(static_cast<int>(_object.getPosition().x),
		static_cast<int>(_object.getPosition().y),
		static_cast<int>(_object.getGlobalBounds().width),
		static_cast<int>(_object.getGlobalBounds().height));

	if (_rect.contains(Mouse::getPosition(_window)))
		return true;

	return false;
}

Vector2i InputManager::GetMousePosition(RenderWindow& _window)
{
	return Mouse::getPosition(_window);
}