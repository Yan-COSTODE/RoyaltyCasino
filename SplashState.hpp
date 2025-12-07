#pragma once

#include <SFML/Graphics.hpp>
#include "State.hpp"
#include "Game.hpp"

using namespace sf;

class SplashState : public State
{
private:
	GameDataRef data;
	Clock clock;
	Sprite background;
	
public:
	SplashState(GameDataRef _data);

	void Init();
	void HandleInput();
	void Update(float _delta);
	void Draw(float _delta);
};