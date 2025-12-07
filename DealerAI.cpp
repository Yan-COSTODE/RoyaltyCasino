#include "DealerAI.hpp"

DealerAI::DealerAI()
{
}

DealerAI::DealerAI(GameDataRef _data)
{
	stats = PlayerStats(_data);
}

bool DealerAI::CheckForInsurance()
{
	if (GetUpcardValue() > 10)
		return true;

	return false;
}

int DealerAI::GetUpcardValue()
{
	return stats.GetPointFromCard(stats.GetCard(0, 1));
}

void DealerAI::Decide()
{
	if (stats.GetPoints(0) <= 16)
		stats.Hit(0);
	else
		stats.SetHasFinishedRound(true);
}
