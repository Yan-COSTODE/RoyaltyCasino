#pragma once
#include "PlayerStats.hpp"
#include <SFML/Graphics.hpp>

class Player
{
private:
	string currentBet;
	bool inputValidated;
	bool hasInsurance;

public:
	PlayerStats stats;

public:
	Player();
	Player(GameDataRef _data);
	void ResetPlayer();
	void GetPlayerInput(Uint32 _unicode);
	void EraseInput();
	void ValidateInput();
	bool IsInputValidated();
	bool HasInsurance();
	void Insurance();
	void Surrender();

};

