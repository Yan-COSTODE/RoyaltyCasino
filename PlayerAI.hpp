#pragma once
#include "Player.hpp"

class PlayerAI
{
public:
	PlayerStats stats;

public:
	PlayerAI();
	PlayerAI(GameDataRef _data);
	void Decide(int _dealerCard);
};

