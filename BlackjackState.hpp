#pragma once

#include <SFML/Graphics.hpp>
#include "State.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "PlayerAI.hpp"
#include "DealerAI.hpp"

class BlackjackState : public State
{
private:
	GameDataRef data;
	Clock clock;
	Clock secondClock;
	Clock clickDebugClock;
	Clock popupClock;
	Sprite background;
	Sprite pauseButton;
	Sprite deckCard;
	Sprite stayButton;
	Sprite hitButton;
	Sprite doubleButton;
	Sprite splitButton;
	Sprite insuranceButton;
	Sprite surrenderButton;
	Sprite pointer;
	Text popupMoneyText;
	Text stayText;
	Text hitText;
	Text doubleText;
	Text splitText;
	Text insuranceText;
	Text surrenderText;
	Text moneyText;
	Text insuranceMoneyText;
	int gameState;
	int currentPlayer;
	int currentStack;
	Player player;
	PlayerAI playerAI[4];
	DealerAI dealerAI;

public:
	BlackjackState(GameDataRef _data);

	void Init();
	void HandleInput();
	void Update(float _delta);
	void Draw(float _delta);

private:
	void BettingRound();
	void StartRound();
	void InsuranceRound();
	void DecisionRound();
	void EndRound();
	void NextPlayer();
	void NextState();
	void DrawPlayersCard();
	void ResetPlayers();
	void NextStack();
	void SetHovered(Sprite& _sprite, Text& _text, bool _status, int _layoutOrder, float _textOffset = 0);
	void UpdatePointerPosition();
	void SetPopupMoney(int _amount);
	void UpdatePopupMoney();
};

