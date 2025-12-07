#pragma once

#include <SFML/Graphics.hpp>
#include "State.hpp"
#include "Game.hpp"

using namespace sf;
using namespace std;

class GameOverState : public State
{
private:
	GameDataRef data;
	Sprite retryButton;
	Sprite homeButton;

public:
	GameOverState(GameDataRef _data);

	void Init();
	void HandleInput();
	void Update(float _delta);
	void Draw(float _delta);
};