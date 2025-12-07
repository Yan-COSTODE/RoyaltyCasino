#include "PlayerStats.hpp"

PlayerStats::PlayerStats() {}

PlayerStats::PlayerStats(GameDataRef _data)
{
	data = _data;
}

void PlayerStats::AddCard(Card _card, int _stack)
{
	// Je crée une pile si elle n'existe pas
	while (!HasStack(_stack))
	{
		cards.push_back(vector<Card>());
		cardSprites.push_back(vector<Sprite>());
	}

	// J'ajoute une carte dans ma pile
	Sprite _cardSprite;
	_cardSprite.setTexture(data->assets.LoadAndGetTexture(_card.Color + _card.Value, RES_FILEPATH + _card.Color + _card.Value));
	cards[_stack].push_back(_card);
	cardSprites[_stack].push_back(_cardSprite);
}

void PlayerStats::RemoveCard(int _stack)
{
	cards[_stack].pop_back();
	cardSprites[_stack].pop_back();

	if (cards[_stack].size() <= 0)
	{
		cards.erase(cards.begin() + _stack);
		cardSprites.erase(cardSprites.begin() + _stack);
	}
}

Card PlayerStats::GetCard(int _stack, int _index)
{
	if (!HasCard(_stack, _index))
		return Card();

	return cards[_stack][_index];
}

void PlayerStats::FlipCard(int _stack, int _index)
{
	if (!HasCard(_stack, _index))
		return;

	Card _card = cards[_stack][_index];
	_card.IsFlipped = !_card.IsFlipped;

	if (_card.IsFlipped)
	{
		cards[_stack][_index].IsFlipped = true;
		cardSprites[_stack][_index].setTexture(data->assets.LoadAndGetTexture(BACK_CARD, RES_FILEPATH BACK_CARD));
	}
	else
	{
		cards[_stack][_index].IsFlipped = false;
		cardSprites[_stack][_index].setTexture(data->assets.LoadAndGetTexture(_card.Color + _card.Value, RES_FILEPATH + _card.Color + _card.Value));
	}
}

bool PlayerStats::HasStack(int _stack)
{
	return cards.size() >= _stack + 1;
}

bool PlayerStats::HasCard(int _stack, int _index)
{
	if (!HasStack(_stack))
		return false;

	if (cards[_stack].size() >= _index + 1)
		return true;

	return false;
}

void PlayerStats::ClearStack(int _stack)
{
	int _cardCount = cards[_stack].size();

	for (int i = 0; i < _cardCount; i++)
		RemoveCard(_stack);
}

void PlayerStats::ClearCards()
{
	cards.clear();
	cardSprites.clear();
}

void PlayerStats::Bet(int _amount)
{
	bets.push_back(_amount > money ? money : _amount);
}

void PlayerStats::SetBet(int _stack, int _amount)
{
	while (!(bets.size() >= _stack + 1))
		bets.push_back(0);		

	bets[_stack] = _amount;
}

void PlayerStats::CheckBust()
{
	if(GetPoints(0) > 21)
		SetIsInRound(false);
}

void PlayerStats::CheckNatural()
{
	if (naturalChecked)
		return;

	if (GetPoints(0) == 21)
	{
		AddMoney(GetBet() * 2.5);
		SetIsInRound(false);
	}

	naturalChecked = true;
}

void PlayerStats::Surrender()
{
	AddMoney(GetBet() * 0.5);
	SetIsInRound(false);
}

void PlayerStats::Split(int _stack)
{
	RemoveMoney(GetBet());
	AddCard(cards[_stack].back(), cards.size());
	SetBet(cards.size() - 1, GetBet());
	RemoveCard(_stack);
}

void PlayerStats::DoublingDown(int _stack)
{
	RemoveMoney(GetBet());
	SetBet(_stack, GetBet() * 2);
	AddCard(data->assets.RandomCard(), _stack);
	cards[_stack].back().IsSideways = true;
}

void PlayerStats::Hit(int _stack)
{
	AddCard(data->assets.RandomCard(), _stack);
}

void PlayerStats::CheckWin(int _dealerTotal)
{
	if (!isInRound)
		return;

	int _stackCount = cards.size();

	for (int i = 0; i < _stackCount; i++)
	{
		int _points = GetPoints(i);

		if (_points == _dealerTotal)
			AddMoney(bets[i]);
		else if (_points > _dealerTotal && _points <= 21)
			AddMoney(bets[i] * 2.5);
		else if(_dealerTotal > 21 && _points <= 21)
			AddMoney(bets[i] * 2.5);
	}
}

void PlayerStats::AddMoney(int _amount)
{
	money += _amount;
}

bool PlayerStats::RemoveMoney(int _amount)
{
	money -= _amount;
	return money <= 0;
}

void PlayerStats::DrawCards(float _x, float _y, float _rotation, bool _bet, bool _point)
{
	int _stackCount = cards.size();

	for (int i = 0; i < _stackCount; i++)
	{
		int _stackIndex = _stackCount - 1 - i;
		int _cardCount = cards[_stackIndex].size();

		for (int j = 0; j < _cardCount; j++)
			DrawCard(_stackIndex, j, _x, _y, _rotation);

		if(_point)
			DrawPoints(_stackIndex, _x, _y, _rotation);
	}


	if (_bet)
	{
		int _stackCount = bets.size();

		for(int i = 0; i < _stackCount; i++)
			DrawBet(i, _x, _y, _rotation);
	}
}

int PlayerStats::GetPoints(int _stack)
{
	if (!HasStack(_stack))
		return 0;

	int _cardCount = cards[_stack].size();
	int _points = 0;

	for (int i = 0; i < _cardCount; i++)
		_points += GetPointFromCard(cards[_stack][i]);

	if (_points > 21 && HasAce(_stack) && _cardCount > 2)
		_points -= 10;
	if (_points > 21 && HasPairsOfType(_stack, ACE_CARD) && _cardCount > 2)
		_points -= 10;

	return _points;
}

Vector2f PlayerStats::RotateVector(float _x, float _y, float _angle)
{
	float _cos = cos(Deg2Rad(_angle));
	float _sin = sin(Deg2Rad(_angle));
	return Vector2f((_cos * _x) - (_sin * _y), (_sin * _x) + (_cos * _y));
}

float PlayerStats::Deg2Rad(float _angle)
{
	static const double pi_on_180 = (4.0 * atan(1.0)) / 180.0;
	return _angle * pi_on_180;
}

void PlayerStats::DrawCard(int _stack, int _index, float _x, float _y, float _rotation)
{
	Card _card = cards[_stack][_index];
	Sprite _cardSprite = cardSprites[_stack][_index];
	_cardSprite.setScale(DOUBLE(SCALE * 1.5f));
	Vector2f _offset = RotateVector(STACK_OFFSET * _stack + CARD_OFFSET * _index, CARD_OFFSET * _index + (_card.IsSideways ? SIDEWAY_OFFSET : 0), -_rotation);
	_cardSprite.setPosition(_x + _offset.x, _y - _offset.y);
	_cardSprite.setRotation(_card.IsSideways ? _rotation - 90 : _rotation);
	data->window.draw(_cardSprite);
}

int PlayerStats::GetPointFromCard(Card _card)
{
	if (_card.Value == TWO_CARD)
		return 2;
	else if (_card.Value == THREE_CARD)
		return 3;
	else if (_card.Value == FOUR_CARD)
		return 4;
	else if (_card.Value == FIVE_CARD)
		return 5;
	else if (_card.Value == SIX_CARD)
		return 6;
	else if (_card.Value == SEVEN_CARD)
		return 7;
	else if (_card.Value == EIGHT_CARD)
		return 8;
	else if (_card.Value == NINE_CARD)
		return 9;
	else if (_card.Value == TEN_CARD || _card.Value == JACK_CARD || _card.Value == QUEEN_CARD || _card.Value == KING_CARD)
		return 10;
	else
		return 11;
}

int PlayerStats::GetMoney()
{
	return money;
}

int PlayerStats::GetBet()
{
	return bets[0];
}

void PlayerStats::Reset()
{
	ClearCards();
	bets.clear();
	isInRound = true;
	hasFinishedRound = false;
	naturalChecked = false;
}

void PlayerStats::SetIsInRound(bool _status)
{
	isInRound = _status;
}

bool PlayerStats::GetIsInRound()
{
	return isInRound;
}

void PlayerStats::SetHasFinishedRound(bool _status)
{
	hasFinishedRound = _status;
}

bool PlayerStats::GetHasFinishedRound()
{
	return hasFinishedRound;
}

int PlayerStats::GetStackCount()
{
	return cards.size();
}

int PlayerStats::GetCardCount(int _stack)
{
	return cards[_stack].size();
}

bool PlayerStats::HasPairs(int _stack)
{
	int _size = cards[_stack].size();

	if (_size <= 1)
		return false;

	for (int i = 0; i < _size - 1; i++)
	{
		Card _first = cards[_stack][i];
		Card _second = cards[_stack][i + 1];

		if (_first.Value == _second.Value)
			return true;
	}

	return false;
}

bool PlayerStats::HasPairsOfType(int _stack, string _value)
{
	int _size = cards[_stack].size();

	if (_size <= 1)
		return false;

	for (int i = 0; i < _size - 1; i++)
	{
		Card _first = cards[_stack][i];
		Card _second = cards[_stack][i + 1];

		if (_first.Value == _second.Value && _first.Value == _value)
			return true;
	}

	return false;
}

bool PlayerStats::HasAce(int _stack)
{
	if (!HasStack(_stack))
		return false;

	int _cardCount = cards[_stack].size();

	for (int i = 0; i < _cardCount; i++)
	{
		if (cards[_stack][i].Value == ACE_CARD)
			return true;
	}

	return false;
}

void PlayerStats::DrawBet(int _stack, float _x, float _y, float _rotation)
{
	Text bet;
	bet.setFont(data->assets.GetFont("Ancient Font"));
	bet.setString("$" + to_string(bets[_stack]));
	bet.setFillColor(COLOR_WHITE);
	bet.setScale(DOUBLE(SCALE));
	Vector2f _offset = RotateVector(STACK_OFFSET * _stack, BET_OFFSET, -_rotation);
	bet.setPosition(_x + _offset.x, _y - _offset.y);
	bet.setRotation(_rotation);
	data->window.draw(bet);
}

void PlayerStats::DrawPoints(int _stack, float _x, float _y, float _rotation)
{
	Text points;
	points.setFont(data->assets.GetFont("Ancient Font"));
	points.setString(to_string(GetPoints(_stack)));
	points.setFillColor(COLOR_WHITE);
	points.setScale(DOUBLE(SCALE));
	Vector2f _offset = RotateVector(_rotation == 180 ? -30 : POINT_OFFSET + STACK_OFFSET * _stack, _rotation == 180 ? -20 : BET_OFFSET,  -_rotation);
	points.setPosition(_x + _offset.x, _y - _offset.y);
	points.setRotation(_rotation == 180 ? 0 : _rotation);
	data->window.draw(points);
}
