#include "SplashState.hpp"
#include <sstream>
#include <iostream>
#include "DEFINITIONS.hpp"
#include "MainMenuState.hpp"

SplashState::SplashState(GameDataRef _data) : data(_data) {}

void SplashState::Init()
{
	data->assets.LoadTexture("Splash State Background", SPLASH_SCENE_BACKGROUND_FILEPATH);
	background.setTexture(data->assets.GetTexture("Splash State Background"));
	background.setScale(SCALE, SCALE);
}

void SplashState::HandleInput()
{
	Event _event;

	while (data->window.pollEvent(_event))
	{
		if (Event::Closed == _event.type)
			data->window.close();
	}
}

void SplashState::Update(float _delta)
{
	if (clock.getElapsedTime().asSeconds() > SPLASH_STATE_SHOW_TIME)
		data->machine.AddState(StateRef(new MainMenuState(data)));
}

void SplashState::Draw(float _delta)
{
	data->window.clear();
	data->window.draw(background);
	data->window.display();
}