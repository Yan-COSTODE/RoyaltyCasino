#pragma once

#include <SFML/Graphics.hpp>
#include "State.hpp"
#include "Game.hpp"

using namespace sf;
using namespace std;

class MainMenuState : public State
{
private:
	GameDataRef data;
	Sprite background;
	Sprite blackjackButton;
	Sprite rouletteButton;
	Sprite title;
	Text blackjackText;
	Text rouletteText;

public:
	MainMenuState(GameDataRef _data);

	void Init();
	void HandleInput();
	void Update(float _delta);
	void Draw(float _delta);
	void SetHovered(Sprite& _sprite, Text& _text, bool _status, float _textOffset = 0);
};