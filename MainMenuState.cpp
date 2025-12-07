#include "MainMenuState.hpp"
#include <sstream>
#include <iostream>
#include "DEFINITIONS.hpp"
#include "BlackjackState.hpp"

MainMenuState::MainMenuState(GameDataRef _data) : data(_data) {}

void MainMenuState::Init()
{
	data->assets.LoadTexture("Background", MAIN_MENU_BACKGROUND_FILEPATH);
	data->assets.LoadTexture("Big Button", MAIN_MENU_BIG_BUTTON_FILEPATH);
	data->assets.LoadTexture("Big Button Locked", MAIN_MENU_BIG_BUTTON_LOCKED_FILEPATH);
	data->assets.LoadTexture("Game Title", MAIN_MENU_TITLE_FILEPATH);
	data->assets.LoadFont("Ancient Font", ANCIENT_FONT_FILEPATH);

	background.setTexture(data->assets.GetTexture("Background"));
	blackjackButton.setTexture(data->assets.GetTexture("Big Button"));
	rouletteButton.setTexture(data->assets.GetTexture("Big Button Locked"));
	title.setTexture(data->assets.GetTexture("Game Title"));
	blackjackText.setFont(data->assets.GetFont("Ancient Font"));
	rouletteText.setFont(data->assets.GetFont("Ancient Font"));

	blackjackText.setString("BLACKJACK");
	rouletteText.setString("ROULETTE");
	blackjackText.setCharacterSize(50);
	rouletteText.setCharacterSize(50);
	blackjackText.setFillColor(COLOR_WHITE);
	rouletteText.setFillColor(COLOR_BAY_WHARF);


	background.setScale(DOUBLE(SCALE));
	blackjackButton.setScale(DOUBLE(SCALE));
	rouletteButton.setScale(DOUBLE(SCALE));
	title.setScale(DOUBLE(SCALE));
	blackjackText.setScale(DOUBLE(SCALE));
	rouletteText.setScale(DOUBLE(SCALE));

	blackjackButton.setPosition(SCREEN_RELATIVE(0.7, 0.58, blackjackButton));
	rouletteButton.setPosition(SCREEN_RELATIVE(0.7, 0.42, rouletteButton));
	title.setPosition(SCREEN_RELATIVE(0.25, 0.5, title));
	blackjackText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, 0.8, blackjackButton, blackjackText));
	rouletteText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, 0.8, rouletteButton, rouletteText));
}

void MainMenuState::HandleInput()
{
	Event _event;

	while (data->window.pollEvent(_event))
	{
		if (Event::Closed == _event.type)
			data->window.close();

		if (data->inputs.IsSpriteClicked(blackjackButton, Mouse::Left, data->window))
			data->machine.AddState(StateRef(new BlackjackState(data)));

		SetHovered(blackjackButton, blackjackText, data->inputs.IsSpriteHovered(blackjackButton, data->window));
	}
}

void MainMenuState::Update(float _delta) {}

void MainMenuState::Draw(float _delta)
{
	data->window.clear();
	data->window.draw(background);
	data->window.draw(rouletteButton);
	data->window.draw(rouletteText);
	data->window.draw(blackjackButton);
	data->window.draw(blackjackText);
	data->window.draw(title);
	data->window.display();
}

void MainMenuState::SetHovered(Sprite& _sprite, Text& _text, bool _status, float _textOffset)
{
	_sprite.setScale(DOUBLE(SCALE * (_status ? HOVER_SCALE_MUL : 1)));
	_text.setScale(DOUBLE(SCALE * (_status ? HOVER_SCALE_MUL : 1)));
	_sprite.setPosition(SCREEN_RELATIVE(0.7, 0.58, _sprite));
	_text.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, 0.8, _sprite, _text));
}
