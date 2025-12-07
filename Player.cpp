#include "Player.hpp"
#include <iostream>

Player::Player() {}

Player::Player(GameDataRef _data)
{
	stats = PlayerStats(_data);
}

void Player::ResetPlayer()
{
	stats.Reset();
	inputValidated = false;
	currentBet = "10";
	stats.SetBet(0, stoi(currentBet));
}

void Player::GetPlayerInput(Uint32 _unicode)
{
	if (_unicode < 48 || _unicode > 57 || inputValidated)
		return;

	currentBet += _unicode;
	int _bet = stoi(currentBet);
	_bet = _bet > 500 ? 500 : _bet < 2 ? 2 : _bet;
	currentBet = to_string(_bet);
	stats.SetBet(0, _bet);
}

void Player::EraseInput()
{
	if (currentBet.size() > 0)
	{
		currentBet.pop_back();

		if (currentBet.size() == 0)
			currentBet = "2";

		int _bet = stoi(currentBet);
		_bet = _bet > 500 ? 500 : _bet < 2 ? 2 : _bet;
		currentBet = to_string(_bet);
		stats.SetBet(0, _bet);
	}
}

void Player::ValidateInput()
{
	if (currentBet.size() > 0)
	{
		if (stoi(currentBet) >= 2)
		{
			inputValidated = true;
			stats.RemoveMoney(stoi(currentBet));
		}
	}
}

bool Player::IsInputValidated()
{
	return inputValidated;
}

bool Player::HasInsurance()
{
	return hasInsurance;
}

void Player::Insurance()
{
	if (hasInsurance)
		return;

	hasInsurance = true;
	stats.RemoveMoney(stats.GetBet() * 0.5);
}

void Player::Surrender()
{
	stats.Surrender();
}
