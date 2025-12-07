#pragma once

#include <SFML/Graphics.hpp>
#include "State.hpp"
#include "Game.hpp"

using namespace sf;
using namespace std;

class PauseState : public State
{
private:
	GameDataRef data;
	Sprite background;
	Sprite homeButton;
	Sprite resumeButton;

public:
	PauseState(GameDataRef _data);

	void Init();
	void HandleInput();
	void Update(float _delta);
	void Draw(float _delta);
};