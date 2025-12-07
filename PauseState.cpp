#include "PauseState.hpp"
#include <sstream>
#include <iostream>
#include "DEFINITIONS.hpp"
#include "MainMenuState.hpp"

PauseState::PauseState(GameDataRef _data) : data(_data) {}

void PauseState::Init()
{
	data->assets.LoadTexture("Pause Menu Background", PAUSE_MENU_BACKGROUND_FILEPATH);
	data->assets.LoadTexture("Resume Button", RESUME_BUTTON_FILEPATH);
	data->assets.LoadTexture("Home Button", HOME_BUTTON_FILEPATH);

	background.setTexture(data->assets.GetTexture("Pause Menu Background"));
	resumeButton.setTexture(data->assets.GetTexture("Resume Button"));
	homeButton.setTexture(data->assets.GetTexture("Home Button"));

	background.setScale(SCALE, SCALE);
	resumeButton.setScale(SCALE, SCALE);
	homeButton.setScale(SCALE, SCALE);

	resumeButton.setPosition(SCREEN_WIDTH / 2 - resumeButton.getGlobalBounds().width / 2, SCREEN_HEIGHT / 3 - resumeButton.getGlobalBounds().height / 2);
	homeButton.setPosition(SCREEN_WIDTH / 2 - homeButton.getGlobalBounds().width / 2, SCREEN_HEIGHT / 3 * 2 - homeButton.getGlobalBounds().height / 2);
}

void PauseState::HandleInput()
{
	Event _event;

	while (data->window.pollEvent(_event))
	{
		if (Event::Closed == _event.type)
			data->window.close();

		if (data->inputs.IsSpriteClicked(resumeButton, Mouse::Left, data->window))
			data->machine.RemoveState();

		if (data->inputs.IsSpriteClicked(homeButton, Mouse::Left, data->window))
		{
			data->machine.RemoveState();
			data->machine.AddState(StateRef(new MainMenuState(data)));
		}
	}
}

void PauseState::Update(float _delta) {}

void PauseState::Draw(float _delta)
{
	data->window.clear();
	data->window.draw(background);
	data->window.draw(resumeButton);
	data->window.draw(homeButton);
	data->window.display();
}