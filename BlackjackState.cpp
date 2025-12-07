#include "BlackjackState.hpp"
#include <sstream>
#include <iostream>
#include <iomanip>
#include "DEFINITIONS.hpp"
#include "MainMenuState.hpp"

BlackjackState::BlackjackState(GameDataRef _data) : data(_data) 
{
	player = Player(_data);
	dealerAI = DealerAI(_data);

	for (int i = 0; i < 4; i++)
		playerAI[i] = PlayerAI(_data);
}

void BlackjackState::Init()
{
	data->assets.LoadTexture("Button", MAIN_MENU_BUTTON_FILEPATH);
	data->assets.LoadTexture("Button Locked", MAIN_MENU_BUTTON_LOCKED_FILEPATH);
	data->assets.LoadTexture("Blackjack Background", BLACKJACK_BACKGROUND_FILEPATH);
	data->assets.LoadTexture("Home Button", HOME_BUTTON_FILEPATH);
	data->assets.LoadTexture("Card Back", RES_FILEPATH BACK_CARD);
	data->assets.LoadTexture("Pointer", POINTER_FILEPATH);
	data->assets.LoadFont("Ancient Font", ANCIENT_FONT_FILEPATH);

	background.setTexture(data->assets.GetTexture("Blackjack Background"));
	pointer.setTexture(data->assets.GetTexture("Pointer"));
	pauseButton.setTexture(data->assets.GetTexture("Home Button"));
	deckCard.setTexture(data->assets.GetTexture("Card Back"));
	stayButton.setTexture(data->assets.GetTexture("Button Locked"));
	hitButton.setTexture(data->assets.GetTexture("Button Locked"));
	doubleButton.setTexture(data->assets.GetTexture("Button Locked"));
	splitButton.setTexture(data->assets.GetTexture("Button Locked"));
	insuranceButton.setTexture(data->assets.GetTexture("Button Locked"));
	surrenderButton.setTexture(data->assets.GetTexture("Button Locked"));
	stayText.setFont(data->assets.GetFont("Ancient Font"));
	hitText.setFont(data->assets.GetFont("Ancient Font"));
	doubleText.setFont(data->assets.GetFont("Ancient Font"));
	splitText.setFont(data->assets.GetFont("Ancient Font"));
	insuranceText.setFont(data->assets.GetFont("Ancient Font"));
	surrenderText.setFont(data->assets.GetFont("Ancient Font"));
	moneyText.setFont(data->assets.GetFont("Ancient Font"));
	insuranceMoneyText.setFont(data->assets.GetFont("Ancient Font"));
	popupMoneyText.setFont(data->assets.GetFont("Ancient Font"));

	stayText.setString("STAY");
	hitText.setString("HIT");
	doubleText.setString("DOUBLE");
	splitText.setString("SPLIT");
	insuranceText.setString("INSURANCE");
	surrenderText.setString("SURRENDER");
	insuranceMoneyText.setString("");
	popupMoneyText.setString("");
	moneyText.setString("$" + to_string(player.stats.GetMoney()));

	stayText.setFillColor(COLOR_BAY_WHARF);
	hitText.setFillColor(COLOR_BAY_WHARF);
	doubleText.setFillColor(COLOR_BAY_WHARF);
	splitText.setFillColor(COLOR_BAY_WHARF);
	insuranceText.setFillColor(COLOR_BAY_WHARF);
	surrenderText.setFillColor(COLOR_BAY_WHARF);
	moneyText.setFillColor(COLOR_WHITE);
	popupMoneyText.setFillColor(COLOR_WHITE);
	insuranceMoneyText.setFillColor(COLOR_WHITE);

	background.setScale(DOUBLE(SCALE));
	pointer.setScale(DOUBLE(SCALE * 0.1f));
	pauseButton.setScale(DOUBLE(SCALE));
	deckCard.setScale(DOUBLE(SCALE * 1.5f));
	stayButton.setScale(DOUBLE(SCALE));
	hitButton.setScale(DOUBLE(SCALE));
	doubleButton.setScale(DOUBLE(SCALE));
	splitButton.setScale(DOUBLE(SCALE));
	insuranceButton.setScale(DOUBLE(SCALE));
	surrenderButton.setScale(DOUBLE(SCALE));
	stayText.setScale(DOUBLE(SCALE));
	hitText.setScale(DOUBLE(SCALE));
	doubleText.setScale(DOUBLE(SCALE));
	splitText.setScale(DOUBLE(SCALE));
	insuranceText.setScale(DOUBLE(SCALE));
	surrenderText.setScale(DOUBLE(SCALE));
	moneyText.setScale(DOUBLE(SCALE));
	popupMoneyText.setScale(DOUBLE(SCALE));
	insuranceMoneyText.setScale(DOUBLE(SCALE));

	moneyText.setCharacterSize(30 * 3);
	popupMoneyText.setCharacterSize(30 * 1.5);

	pauseButton.setPosition(SCREEN_RELATIVE_PIVOT(0.99, 0.99, 1, 0, pauseButton));
	deckCard.setPosition(DECK_STACK(deckCard));
	stayButton.setPosition(SCREEN_RELATIVE_PIVOT(LIST_LAYOUT( 6, 1), 0.02, 0.5, 1, stayButton));
	hitButton.setPosition(SCREEN_RELATIVE_PIVOT(LIST_LAYOUT(6, 2), 0.02, 0.5, 1, hitButton));
	doubleButton.setPosition(SCREEN_RELATIVE_PIVOT(LIST_LAYOUT(6, 3), 0.02, 0.5, 1, doubleButton));
	splitButton.setPosition(SCREEN_RELATIVE_PIVOT(LIST_LAYOUT(6, 4), 0.02, 0.5, 1, splitButton));
	insuranceButton.setPosition(SCREEN_RELATIVE_PIVOT(LIST_LAYOUT(6, 5), 0.02, 0.5, 1, insuranceButton));
	surrenderButton.setPosition(SCREEN_RELATIVE_PIVOT(LIST_LAYOUT(6, 6), 0.02, 0.5, 1, surrenderButton));
	stayText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, 0.8, stayButton, stayText));
	hitText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, 0.8, hitButton, hitText));
	doubleText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, 0.8, doubleButton, doubleText));
	splitText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, 0.8, splitButton, splitText));
	insuranceText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, 0.8, insuranceButton, insuranceText));
	insuranceMoneyText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 1.1, 0.5, 1, insuranceButton, insuranceText));
	surrenderText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, 0.8, surrenderButton, surrenderText));
	moneyText.setPosition(SCREEN_RELATIVE_PIVOT(0.01, 1, 0, 0, moneyText));
	popupMoneyText.setPosition(SCREEN_RELATIVE_PIVOT(0.01, .9, 0, 0, moneyText));

	gameState = STATE_ROUND_BET;
	currentPlayer = 0;
	currentStack = 0;
	ResetPlayers();
	srand(time(NULL));
}

void BlackjackState::HandleInput()
{
	Event _event;

	while (data->window.pollEvent(_event))
	{
		if (Event::Closed == _event.type)
			data->window.close();

		if (Event::TextEntered == _event.type && gameState == STATE_ROUND_BET)
			player.GetPlayerInput(_event.text.unicode);

		if (Event::KeyPressed == _event.type && gameState == STATE_ROUND_BET)
		{
			if (_event.key.code == Keyboard::Enter)
				player.ValidateInput();
			else if (_event.key.code == Keyboard::BackSpace)
				player.EraseInput();
		}

		if (clickDebugClock.getElapsedTime().asSeconds() > CLICK_DEBUG_DELAY)
		{
			if (data->inputs.IsSpriteClicked(pauseButton, Mouse::Left, data->window))
			{
				data->machine.RemoveState();
				data->machine.AddState(StateRef(new MainMenuState(data)));
				clickDebugClock.restart();
			}

			if (data->inputs.IsSpriteClicked(stayButton, Mouse::Left, data->window))
			{
				if (gameState != STATE_ROUND_DECISION || currentPlayer != 3)
					return;

				NextStack();
				clickDebugClock.restart();
			}

			if (data->inputs.IsSpriteClicked(hitButton, Mouse::Left, data->window))
			{
				if (gameState != STATE_ROUND_DECISION || currentPlayer != 3)
					return;

				player.stats.Hit(currentStack);

				if (player.stats.GetPoints(currentStack) > 21)
					NextStack();

				clickDebugClock.restart();
			}

			if (data->inputs.IsSpriteClicked(doubleButton, Mouse::Left, data->window))
			{
				if (gameState != STATE_ROUND_DECISION || currentPlayer != 3)
					return;

				player.stats.DoublingDown(currentStack);
				SetPopupMoney(player.stats.GetBet());
				NextStack();
				clickDebugClock.restart();
			}

			if (data->inputs.IsSpriteClicked(splitButton, Mouse::Left, data->window))
			{
				if (gameState != STATE_ROUND_DECISION || currentPlayer != 3)
					return;

				player.stats.Split(currentStack);
				SetPopupMoney(player.stats.GetBet());

				if (player.stats.GetPointFromCard(player.stats.GetCard(currentStack + 1, 0)) == 11)
				{
					player.stats.DoublingDown(currentStack);
					SetPopupMoney(player.stats.GetBet());
					NextStack();
					player.stats.DoublingDown(currentStack);
					SetPopupMoney(player.stats.GetBet());
					NextStack();
				}

				clickDebugClock.restart();
			}

			if (data->inputs.IsSpriteClicked(insuranceButton, Mouse::Left, data->window))
			{
				if (gameState != STATE_ROUND_INSURANCE)
					return;

				player.Insurance();
				SetPopupMoney(player.stats.GetBet() * 0.5);
				clickDebugClock.restart();
			}

			if (data->inputs.IsSpriteClicked(surrenderButton, Mouse::Left, data->window))
			{
				if (gameState != STATE_ROUND_DECISION || currentPlayer != 3)
					return;

				player.Surrender();
				SetPopupMoney(player.stats.GetBet() * 0.5);
				clickDebugClock.restart();
			}
		}

		SetHovered(stayButton, stayText, data->inputs.IsSpriteHovered(stayButton, data->window) && gameState == STATE_ROUND_DECISION, 1);
		SetHovered(hitButton, hitText, data->inputs.IsSpriteHovered(hitButton, data->window) && gameState == STATE_ROUND_DECISION, 2);
		SetHovered(doubleButton, doubleText, data->inputs.IsSpriteHovered(doubleButton, data->window) && gameState == STATE_ROUND_DECISION, 3, -0.2);
		SetHovered(splitButton, splitText, data->inputs.IsSpriteHovered(splitButton, data->window) && gameState == STATE_ROUND_DECISION && player.stats.HasPairs(0), 4, -0.2);
		SetHovered(insuranceButton, insuranceText, data->inputs.IsSpriteHovered(insuranceButton, data->window) && gameState == STATE_ROUND_INSURANCE, 5, gameState == STATE_ROUND_INSURANCE ? -0.2 : 0);
		SetHovered(surrenderButton, surrenderText, data->inputs.IsSpriteHovered(surrenderButton, data->window) && gameState == STATE_ROUND_DECISION && player.stats.GetCardCount(0) == 2, 6, -0.2);
		pauseButton.setScale(DOUBLE(SCALE * (data->inputs.IsSpriteHovered(pauseButton, data->window) ? HOVER_SCALE_MUL : 1)));
	}
}

void BlackjackState::Update(float _delta) 
{
	BettingRound();
	StartRound();
	InsuranceRound();
	DecisionRound();
	EndRound();
	UpdatePointerPosition();
	UpdatePopupMoney();
}

void BlackjackState::Draw(float _delta)
{
	data->window.clear();
	data->window.draw(background);
	data->window.draw(pauseButton);
	data->window.draw(deckCard);

	if ((gameState == STATE_ROUND_INSURANCE || gameState == STATE_ROUND_DECISION) && currentPlayer == 3)
	{
		data->window.draw(stayButton);
		data->window.draw(stayText);
		data->window.draw(hitButton);
		data->window.draw(hitText);
		data->window.draw(doubleButton);
		data->window.draw(doubleText);
		data->window.draw(splitButton);
		data->window.draw(splitText);
		data->window.draw(insuranceButton);
		data->window.draw(insuranceText);
		data->window.draw(insuranceMoneyText);
		data->window.draw(surrenderButton);
		data->window.draw(surrenderText);
	}

	DrawPlayersCard();
	data->window.draw(pointer);
	data->window.draw(moneyText);

	if(popupClock.getElapsedTime().asSeconds() < POPUP_DURATION)
		data->window.draw(popupMoneyText);

	data->window.display();
}

void BlackjackState::BettingRound()
{
	if (gameState != STATE_ROUND_BET)
		return;

	currentPlayer = 3;

	if (player.IsInputValidated())
	{
		for (int i = 0; i < 4; i++)
			playerAI[i].stats.Bet(rand() % 500);

		moneyText.setString("$" + to_string(player.stats.GetMoney()));
		SetPopupMoney(-player.stats.GetBet());
		NextState();
	}
}

void BlackjackState::StartRound()
{
	if (gameState != STATE_ROUND_START_1 && gameState != STATE_ROUND_START_2)
		return;

	if (clock.getElapsedTime().asSeconds() < DRAWING_DELAY)
		return;

	clock.restart();
	Card _card = data->assets.RandomCard();

	if (currentPlayer == 0)
	{
		dealerAI.stats.AddCard(_card, 0);

		if (gameState == STATE_ROUND_START_1)
			dealerAI.stats.FlipCard(0, 0);
	}
	else if (currentPlayer == 3)
	{
		player.stats.AddCard(_card, 0);
		doubleText.setString("DOUBLE ($" + to_string(player.stats.GetBet()) + ")");
		splitText.setString("SPLIT ($" + to_string(player.stats.GetBet()) + ")");
		surrenderText.setString("SURRENDER ($" + to_string(player.stats.GetBet() / 2) + ")");
	}
	else
	{
		if (currentPlayer <= 2)
			playerAI[currentPlayer - 1].stats.AddCard(_card, 0);
		else
			playerAI[currentPlayer - 2].stats.AddCard(_card, 0);
	}

	NextPlayer();
}

void BlackjackState::InsuranceRound()
{
	if (gameState != STATE_ROUND_INSURANCE)
		return;

	moneyText.setString("$" + to_string(player.stats.GetMoney()));

	if (dealerAI.CheckForInsurance())
	{
		stringstream _stream;
		_stream << fixed << setprecision(1) << INSURANCE_TIME - clock.getElapsedTime().asSeconds();
		insuranceText.setString("INSURANCE (" + _stream.str() + "s)");
		insuranceText.setFillColor(COLOR_WHITE);
		insuranceButton.setTexture(data->assets.GetTexture("Button"));
		currentPlayer = 3;

		if (player.HasInsurance())
		{
			stringstream _streamString;
			_streamString << fixed << setprecision(0) << player.stats.GetBet() * 0.5;
			insuranceMoneyText.setString("$" + _streamString.str());
			insuranceMoneyText.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 1.1, 0.5, 1, insuranceButton, insuranceMoneyText));
		}

		if (clock.getElapsedTime().asSeconds() > INSURANCE_TIME)
		{
			insuranceMoneyText.setString("");
			insuranceText.setString("INSURANCE");
			insuranceText.setFillColor(COLOR_BAY_WHARF);
			insuranceButton.setTexture(data->assets.GetTexture("Button Locked"));

			if (dealerAI.stats.GetPoints(0) == 21)
			{
				dealerAI.stats.FlipCard(0, 0);

				if (player.HasInsurance())
					player.stats.AddMoney(player.stats.GetBet() * 1.5);

				if (player.stats.GetPoints(0) == 21)
					player.stats.AddMoney(player.stats.GetBet());

				if (secondClock.getElapsedTime().asSeconds() < STATE_DELAY)
					return;

				gameState = STATE_ROUND_BET;
				ResetPlayers();
				return;
			}

			NextState();
		}
		else
			secondClock.restart();
	}
	else
		NextState();
}

void BlackjackState::DecisionRound()
{
	if (gameState != STATE_ROUND_DECISION)
		return;

	if (currentPlayer == 0)
		NextPlayer();
	else if (currentPlayer == 3)
	{
		stayText.setFillColor(COLOR_WHITE);
		hitText.setFillColor(COLOR_WHITE);
		doubleText.setFillColor(COLOR_WHITE);
		stayButton.setTexture(data->assets.GetTexture("Button"));
		hitButton.setTexture(data->assets.GetTexture("Button"));
		doubleButton.setTexture(data->assets.GetTexture("Button"));

		if (player.stats.GetCardCount(currentStack) == 2)
		{
			surrenderText.setFillColor(COLOR_WHITE);
			surrenderButton.setTexture(data->assets.GetTexture("Button"));
		}

		if (player.stats.HasPairs(currentStack))
		{
			splitText.setFillColor(COLOR_WHITE);
			splitButton.setTexture(data->assets.GetTexture("Button"));
		}

		player.stats.CheckNatural();

		if (!player.stats.GetIsInRound() || player.stats.GetHasFinishedRound())
		{
			NextStack();
			return;
		}

		clock.restart();
	}
	else if (currentPlayer != 0)
	{
		int _dealerCard = dealerAI.GetUpcardValue();
		playerAI[currentPlayer <= 2 ? currentPlayer - 1 : currentPlayer - 2].stats.CheckNatural();

		if (!playerAI[currentPlayer <= 2 ? currentPlayer - 1 : currentPlayer - 2].stats.GetIsInRound() || playerAI[currentPlayer <= 2 ? currentPlayer - 1 : currentPlayer - 2].stats.GetHasFinishedRound())
		{
			if (clock.getElapsedTime().asSeconds() > PLAYING_DELAY)
				NextPlayer();

			return;
		}

		if (clock.getElapsedTime().asSeconds() < PLAYING_DELAY)
			return;

		clock.restart();
		playerAI[currentPlayer <= 2 ? currentPlayer - 1 : currentPlayer - 2].Decide(_dealerCard);
	}
}

void BlackjackState::EndRound()
{
	if (gameState != STATE_ROUND_END)
		return;

	stayText.setFillColor(COLOR_BAY_WHARF);
	hitText.setFillColor(COLOR_BAY_WHARF);
	doubleText.setFillColor(COLOR_BAY_WHARF);
	surrenderText.setFillColor(COLOR_BAY_WHARF);
	splitText.setFillColor(COLOR_BAY_WHARF);
	splitButton.setTexture(data->assets.GetTexture("Button Locked"));
	surrenderButton.setTexture(data->assets.GetTexture("Button Locked"));
	stayButton.setTexture(data->assets.GetTexture("Button Locked"));
	hitButton.setTexture(data->assets.GetTexture("Button Locked"));
	doubleButton.setTexture(data->assets.GetTexture("Button Locked"));

	if (clock.getElapsedTime().asSeconds() < STATE_DELAY)
		return;

	if(!dealerAI.stats.GetHasFinishedRound())
		clock.restart();

	dealerAI.Decide();

	if (!dealerAI.stats.GetIsInRound() || dealerAI.stats.GetHasFinishedRound())
	{
		if (clock.getElapsedTime().asSeconds() < STATE_DELAY)
			return;

		int _money = player.stats.GetMoney();
		player.stats.CheckWin(dealerAI.stats.GetPoints(0));
		SetPopupMoney(player.stats.GetMoney() - _money);

		for (int i = 0; i < 4; i++)
			playerAI[i].stats.CheckWin(dealerAI.stats.GetPoints(0));

		gameState = STATE_ROUND_BET;
		ResetPlayers();
	}
}

void BlackjackState::NextPlayer()
{
	currentPlayer++;

	if (currentPlayer > 5)
	{
		currentPlayer = 0;
		NextState();
	}
}

void BlackjackState::NextState()
{
	gameState++;
	clock.restart();
	currentPlayer = 0;

	if(gameState == STATE_ROUND_END)
		dealerAI.stats.FlipCard(0, 0);
}

void BlackjackState::DrawPlayersCard()
{
	dealerAI.stats.DrawCards(DEALER_STACK(deckCard), 180, false, gameState == STATE_ROUND_END);
	player.stats.DrawCards(PLAYER_3_STACK(deckCard), 0);
	playerAI[0].stats.DrawCards(PLAYER_1_STACK(deckCard), PLAYER_1_ROTATION);
	playerAI[1].stats.DrawCards(PLAYER_2_STACK(deckCard), PLAYER_2_ROTATION);
	playerAI[2].stats.DrawCards(PLAYER_4_STACK(deckCard), PLAYER_4_ROTATION);
	playerAI[3].stats.DrawCards(PLAYER_5_STACK(deckCard), PLAYER_5_ROTATION);
}

void BlackjackState::ResetPlayers()
{
	dealerAI.stats.Reset();
	player.ResetPlayer();
	moneyText.setString("$" + to_string(player.stats.GetMoney()));
	currentStack = 0;

	for (int i = 0; i < 4; i++)
		playerAI[i].stats.Reset();
}

void BlackjackState::NextStack()
{
	currentStack++;

	if (player.stats.GetStackCount() == currentStack)
	{
		currentStack = 0;
		NextPlayer();
	}
}

void BlackjackState::SetHovered(Sprite& _sprite, Text& _text, bool _status, int _layoutOrder, float _textOffset)
{
	if (_status)
		_status = currentPlayer == 3;

	_sprite.setScale(DOUBLE(SCALE * (_status ? HOVER_SCALE_MUL : 1)));
	_text.setScale(DOUBLE(SCALE * (_status ? HOVER_SCALE_MUL : 1)));
	
	if (_status)
	{
		_sprite.setPosition(SCREEN_RELATIVE_PIVOT(LIST_LAYOUT(6, _layoutOrder), 0.02, 0.5, .95, _sprite));
		_text.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, (0.9 + _textOffset), _sprite, _text));
	}
	else
	{
		_sprite.setPosition(SCREEN_RELATIVE_PIVOT(LIST_LAYOUT(6, _layoutOrder), 0.02, 0.5, 1, _sprite));
		_text.setPosition(OBJECT_RELATIVE_PIVOT(0.5, 0.5, 0.5, (0.8 + _textOffset), _sprite, _text));
	}
}

void BlackjackState::UpdatePointerPosition()
{
	switch (currentPlayer)
	{
	case 0:pointer.setPosition(SCREEN_RELATIVE(0.53, 0.765, pointer));
		pointer.setRotation(0);
		break;
	case 1:pointer.setPosition(SCREEN_RELATIVE(0.16, 0.53, pointer));
		pointer.setRotation(180 + PLAYER_1_ROTATION);
		break;
	case 2:pointer.setPosition(SCREEN_RELATIVE(0.32, 0.45, pointer));
		pointer.setRotation(180 + PLAYER_2_ROTATION);
		break;
	case 3:pointer.setPosition(SCREEN_RELATIVE(0.5, 0.42, pointer));
		pointer.setRotation(180);
		break;
	case 4:pointer.setPosition(SCREEN_RELATIVE(0.67, 0.44, pointer));
		pointer.setRotation(180 + PLAYER_4_ROTATION);
		break;
	case 5:pointer.setPosition(SCREEN_RELATIVE(0.845, 0.51, pointer));
		pointer.setRotation(180 + PLAYER_5_ROTATION);
		break;
	default:
		break;
	}
}

void BlackjackState::SetPopupMoney(int _amount)
{
	popupClock.restart();

	if(_amount != 0)
		popupMoneyText.setString("$" + to_string(abs(_amount)));

	popupMoneyText.setFillColor(_amount > 0 ? COLOR_UFO_GREEN : COLOR_WATERMELON);
}

void BlackjackState::UpdatePopupMoney()
{
	float _time = popupClock.getElapsedTime().asSeconds();
	Color _color = popupMoneyText.getFillColor();
	_color.a = (_time < (POPUP_DURATION * 0.2) ? _time / POPUP_DURATION * 0.2 : _time > (POPUP_DURATION * 0.8) ? ((1 - (_time - POPUP_DURATION * 0.8)) / POPUP_DURATION * 0.2) : 1) * 255;
	popupMoneyText.setFillColor(_color);
}
