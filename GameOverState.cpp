#include "GameOverState.hpp"
#include <sstream>
#include <iostream>
#include "DEFINITIONS.hpp"
#include "MainMenuState.hpp"

GameOverState::GameOverState(GameDataRef _data) : data(_data) {}

void GameOverState::Init()
{
	data->assets.LoadTexture("Retry Button", RETRY_BUTTON_FILEPATH);
	data->assets.LoadTexture("Home Button", HOME_BUTTON_FILEPATH);

	retryButton.setTexture(data->assets.GetTexture("Play Button"));
	homeButton.setTexture(data->assets.GetTexture("Play Button Outer"));

	retryButton.setScale(SCALE, SCALE);
	homeButton.setScale(SCALE, SCALE);

	retryButton.setPosition(SCREEN_WIDTH / 2 - retryButton.getGlobalBounds().width / 2, SCREEN_HEIGHT / 3 - retryButton.getGlobalBounds().height / 2);
	homeButton.setPosition(SCREEN_WIDTH / 2 - homeButton.getGlobalBounds().width / 2, SCREEN_HEIGHT / 3 * 2 - homeButton.getGlobalBounds().height / 2);
}

void GameOverState::HandleInput()
{
	Event _event;

	while (data->window.pollEvent(_event))
	{
		if (Event::Closed == _event.type)
			data->window.close();

		if (data->inputs.IsSpriteClicked(homeButton, Mouse::Left, data->window))
			data->machine.AddState(StateRef(new MainMenuState(data)));
	}
}

void GameOverState::Update(float _delta) {}

void GameOverState::Draw(float _delta)
{
	data->window.clear(Color::Red);
	data->window.draw(retryButton);
	data->window.draw(homeButton);
	data->window.display();
}