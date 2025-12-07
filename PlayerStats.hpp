#pragma once

#include <SFML/Graphics.hpp>
#include "Card.hpp"
#include "DEFINITIONS.hpp"
#include "Game.hpp"

using namespace sf;
using namespace std;

class PlayerStats
{
private:
	GameDataRef data;
	vector<vector<Card>> cards;
	vector<vector<Sprite>> cardSprites;
	vector<int> bets;
	int money = 2000;
	bool isInRound;
	bool hasFinishedRound;
	bool naturalChecked;

public:
	PlayerStats();
	PlayerStats(GameDataRef _data);
	void AddCard(Card _card, int _stack);
	void RemoveCard(int _stack);
	Card GetCard(int _stack, int _index);
	void FlipCard(int _stack, int _index);
	bool HasStack(int _stack);
	bool HasCard(int _stack, int _index);
	void ClearStack(int _stack);
	void ClearCards();
	void Bet(int _amount);
	void SetBet(int _stack, int _amount);
	void AddMoney(int _amount);
	bool RemoveMoney(int _amount);
	void DrawCards(float _x, float _y, float _rotation, bool _bet = true, bool _point = true);
	int GetPoints(int _stack);
	bool HasAce(int _stack);
	int GetPointFromCard(Card _card);
	int GetMoney();
	int GetBet();
	void Reset();
	void SetIsInRound(bool _status);
	bool GetIsInRound();
	void SetHasFinishedRound(bool _status);
	bool GetHasFinishedRound();
	int GetStackCount();
	int GetCardCount(int _stack);
	bool HasPairs(int _stack);
	bool HasPairsOfType(int _stack, string _value);

	void CheckBust();
	void CheckNatural();
	void Surrender();
	void Split(int _stack);
	void DoublingDown(int _stack);
	void Hit(int _stack);
	void CheckWin(int _dealerTotal);

private:
	Vector2f RotateVector(float _x, float _y, float _angle);
	float Deg2Rad(float _angle);
	void DrawCard(int _stack, int _index, float _x, float _y, float _rotation);
	void DrawBet(int _stack, float _x, float _y, float _rotation);
	void DrawPoints(int _stack, float _x, float _y, float _rotation);
};