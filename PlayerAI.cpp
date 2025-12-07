#include "PlayerAI.hpp"

PlayerAI::PlayerAI()
{
}

PlayerAI::PlayerAI(GameDataRef _data)
{
	stats = PlayerStats(_data);
}

void PlayerAI::Decide(int _dealerCard)
{
	const int _stackCount = stats.GetStackCount();
	vector<bool> hasFinished(_stackCount);

	for (int i = 0; i < _stackCount; i++)
	{
		int _points = stats.GetPoints(i);

#pragma region Surrender
		if (_points == 16)
		{
			if (_dealerCard == 9 || _dealerCard == 10 || _dealerCard == 11)
			{
				stats.Surrender();
				continue;
			}
		}

		if (_points == 15)
		{
			if (_dealerCard == 10)
			{
				stats.Surrender();
				continue;
			}
		}
#pragma endregion

#pragma region Pair Splitting
		if (stats.HasPairs(i))
		{
			if (_dealerCard == 2)
			{
				if (_points == 22 || _points == 18 || _points == 16 || _points == 14)
				{
					stats.Split(i);
					continue;
				}

				if (_points == 12 || _points == 6 || _points == 4)
				{
					stats.Split(i);
					stats.DoublingDown(i);
					stats.DoublingDown(i + 1);
					hasFinished[i] = true;
					continue;
				}
			}

			if (_dealerCard == 3)
			{
				if (_points == 22 || _points == 18 || _points == 16 || _points == 14 || _points == 12)
				{
					stats.Split(i);
					continue;
				}

				if (_points == 6 || _points == 4)
				{
					stats.Split(i);
					stats.DoublingDown(i);
					stats.DoublingDown(i + 1);
					hasFinished[i] = true;
					continue;
				}
			}

			if (_dealerCard == 4)
			{
				if (_points == 22 || _points == 18 || _points == 16 || _points == 14 || _points == 12 || _points == 6 || _points == 4)
				{
					stats.Split(i);
					continue;
				}
			}

			if (_dealerCard == 5)
			{
				if (_points == 22 || _points == 18 || _points == 16 || _points == 14 || _points == 12 || _points == 6 || _points == 4)
				{
					stats.Split(i);
					continue;
				}

				if (_points == 8)
				{
					stats.Split(i);
					stats.DoublingDown(i);
					stats.DoublingDown(i + 1);
					hasFinished[i] = true;
					continue;
				}
			}

			if (_dealerCard == 6)
			{
				if (_points == 22 || _points == 18 || _points == 16 || _points == 14 || _points == 12 || _points == 6 || _points == 4)
				{
					stats.Split(i);
					continue;
				}

				if (_points == 8)
				{
					stats.Split(i);
					stats.DoublingDown(i);
					stats.DoublingDown(i + 1);
					hasFinished[i] = true;
					continue;
				}
			}

			if (_dealerCard == 7)
			{
				if (_points == 22 || _points == 16 || _points == 14 || _points == 6 || _points == 4)
				{
					stats.Split(i);
					continue;
				}
			}

			if (_dealerCard == 8 || _dealerCard == 9)
			{
				if (_points == 22 || _points == 18 || _points == 16)
				{
					stats.Split(i);
					continue;
				}
			}

			if (_dealerCard == 10 || _dealerCard == 11)
			{
				if (_points == 22 || _points == 16)
				{
					stats.Split(i);
					continue;
				}
			}
		}
#pragma endregion

#pragma region Soft Totals
		if (stats.HasAce(i) && stats.GetCardCount(i) == 2)
		{
			int _acePoint = _points - 11;

			if (_dealerCard == 2)
			{
				if (_acePoint >= 8)
				{
					hasFinished[i] = true;
					continue;
				}

				if (_acePoint == 7)
				{
					stats.DoublingDown(i);
					hasFinished[i] = true;
					continue;
				}

				stats.Hit(i);
				continue;
			}

			if (_dealerCard == 3)
			{
				if (_acePoint >= 8)
				{
					hasFinished[i] = true;
					continue;
				}

				if (_acePoint == 7 || _acePoint == 6)
				{
					stats.DoublingDown(i);
					hasFinished[i] = true;
					continue;
				}

				stats.Hit(i);
				continue;
			}

			if (_dealerCard == 4)
			{
				if (_acePoint >= 8)
				{
					hasFinished[i] = true;
					continue;
				}

				if (_acePoint == 7 || _acePoint == 6 || _acePoint == 5 || _acePoint == 4)
				{
					stats.DoublingDown(i);
					hasFinished[i] = true;
					continue;
				}

				stats.Hit(i);
				continue;
			}

			if (_dealerCard == 5)
			{
				if (_acePoint >= 8)
				{
					hasFinished[i] = true;
					continue;
				}

				stats.DoublingDown(i);
				hasFinished[i] = true;
				continue;
			}

			if (_dealerCard == 6)
			{
				if (_acePoint >= 9)
				{
					hasFinished[i] = true;
					continue;
				}

				stats.DoublingDown(i);
				hasFinished[i] = true;
				continue;
			}

			if (_dealerCard == 7 || _dealerCard == 8)
			{
				if (_acePoint >= 7)
				{
					hasFinished[i] = true;
					continue;
				}

				stats.Hit(i);
				continue;
			}
			
			if (_dealerCard >= 9 && _dealerCard <= 11)
			{
				if (_acePoint >= 8)
				{
					hasFinished[i] = true;
					continue;
				}

				stats.Hit(i);
				continue;
			}
		}
#pragma endregion

#pragma region Hard Totals
		if (_dealerCard == 2)
		{
			if (_points >= 13)
			{
				hasFinished[i] = true;
				continue;
			}

			if (_points == 11 || _points == 10)
			{
				stats.DoublingDown(i);
				hasFinished[i] = true;
				continue;
			}

			stats.Hit(i);
			continue;
		}

		if (_dealerCard == 3)
		{
			if (_points >= 13)
			{
				hasFinished[i] = true;
				continue;
			}

			if (_points == 11 || _points == 10 || _points == 9)
			{
				stats.DoublingDown(i);
				hasFinished[i] = true;
				continue;
			}

			stats.Hit(i);
			continue;
		}

		if (_dealerCard >= 4 && _dealerCard <= 6)
		{
			if (_points >= 12)
			{
				hasFinished[i] = true;
				continue;
			}

			if (_points == 11 || _points == 10 || _points == 9)
			{
				stats.DoublingDown(i);
				hasFinished[i] = true;
				continue;
			}

			stats.Hit(i);
			continue;
		}

		if (_dealerCard >= 7 && _dealerCard <= 9)
		{
			if (_points >= 17)
			{
				hasFinished[i] = true;
				continue;
			}

			if (_points == 11 || _points == 10)
			{
				stats.DoublingDown(i);
				hasFinished[i] = true;
				continue;
			}

			stats.Hit(i);
			continue;
		}

		if (_dealerCard == 10 || _dealerCard == 11)
		{
			if (_points >= 17)
			{
				hasFinished[i] = true;
				continue;
			}

			if (_points == 11)
			{
				stats.DoublingDown(i);
				hasFinished[i] = true;
				continue;
			}

			stats.Hit(i);
			continue;
		}
#pragma endregion
	}

	bool _finished = true;

	for (int i = 0; i < _stackCount; i++)
	{
		if (hasFinished[i] == false)
			_finished = false;
	}

	stats.SetHasFinishedRound(_finished);
}
