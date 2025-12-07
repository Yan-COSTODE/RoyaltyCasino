#pragma once
#include "PlayerStats.hpp"

class DealerAI
{
public:
	PlayerStats stats;

public:
	DealerAI();
	DealerAI(GameDataRef _data);
	bool CheckForInsurance();
	int GetUpcardValue();
	void Decide();
};

