#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <array>
#include "Game.hpp"

class AI
{
private:
	int aiPiece;
	int playerPiece;
	vector<array<int, 6>> checkMatchVector;
	GameDataRef data;

public:
	AI(int _piece, GameDataRef _data);
	~AI();

	void PlacePiece(int(*_gridArray)[3][3], Sprite _gridPieces[3][3], int* _gameState);

private:
	void CheckSection(array<int, 6> _array, int _piece, int(*_gridArray)[3][3], Sprite _gridPieces[3][3]);
	void CheckIfPieceIsEmpty(int _x1, int _y1, int(*_gridArray)[3][3], Sprite _gridPieces[3][3]);
};