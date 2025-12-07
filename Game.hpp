#pragma once

#include <memory>
#include <string>
#include <SFML/Graphics.hpp>
#include "StateMachine.hpp"
#include "AssetManager.hpp"
#include "InputManager.hpp"

using namespace sf;
using namespace std;

struct GameData
{
	StateMachine machine;
	RenderWindow window;
	AssetManager assets;
	InputManager inputs;
};

typedef shared_ptr<GameData> GameDataRef;

class Game
{
private:
	const float delta = 1.0f / 60.0f;
	Clock clock;
	GameDataRef data = make_shared<GameData>();

public:
	Game(int _width, int _heigth, string _title);

private:
	void Run();
};

