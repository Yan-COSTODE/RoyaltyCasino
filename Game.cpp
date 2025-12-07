#include "Game.hpp"
#include "SplashState.hpp"

Game::Game(int _width, int _heigth, string _title)
{
	data->window.create(VideoMode(_width, _heigth), _title, Style::Close | Style::Titlebar);
	data->window.setFramerateLimit(60);
	data->machine.AddState(StateRef(new SplashState(data)));
	Run();
}

void Game::Run()
{
	float _newTime, _frameTime, _interpolation;
	float _currentTime = clock.getElapsedTime().asSeconds();
	float _accumulator = 0.0f;

	while (data->window.isOpen())
	{
		data->machine.ProcessStateChanges(); 
		_newTime = clock.getElapsedTime().asSeconds();
		_frameTime = _newTime - _currentTime;

		if (_frameTime > 0.25f)
			_frameTime = 0.25f;

		_currentTime = _newTime;
		_accumulator += _frameTime;

		while (_accumulator >= delta)
		{
			data->machine.GetActiveState()->HandleInput();
			data->machine.GetActiveState()->Update(delta);
			_accumulator -= delta;
		}

		_interpolation = _accumulator / delta;
		data->machine.GetActiveState()->Draw(_interpolation);
	}
}