#include "AI.hpp"
#include <iostream>
#include "DEFINITIONS.hpp"

using namespace std;

AI::AI(int _piece, GameDataRef _data)
{
	playerPiece = _piece;
	data = _data;

	if (playerPiece == O_PIECE)
		aiPiece = X_PIECE;
	else
		aiPiece = O_PIECE;

	checkMatchVector.push_back({ 0, 2, 1, 2, 2, 2 });
	checkMatchVector.push_back({ 0, 2, 0, 1, 0, 0 });
	checkMatchVector.push_back({ 0, 2, 1, 1, 2, 0 });
	checkMatchVector.push_back({ 2, 2, 1, 2, 0, 2 });
	checkMatchVector.push_back({ 2, 2, 2, 1, 2, 0 });
	checkMatchVector.push_back({ 2, 2, 1, 1, 0, 0 });
	checkMatchVector.push_back({ 0, 0, 0, 1, 0, 2 });
	checkMatchVector.push_back({ 0, 0, 1, 0, 2, 0 });
	checkMatchVector.push_back({ 0, 0, 1, 1, 2, 2 });
	checkMatchVector.push_back({ 2, 0, 2, 1, 2, 2 });
	checkMatchVector.push_back({ 2, 0, 1, 0, 0, 0 });
	checkMatchVector.push_back({ 2, 0, 1, 1, 0, 2 });
	checkMatchVector.push_back({ 0, 1, 1, 1, 2, 1 });
	checkMatchVector.push_back({ 1, 2, 1, 1, 1, 0 });
	checkMatchVector.push_back({ 2, 1, 1, 1, 0, 1 });
	checkMatchVector.push_back({ 1, 0, 1, 1, 1, 2 });
	checkMatchVector.push_back({ 0, 1, 2, 1, 1, 1 });
	checkMatchVector.push_back({ 1, 2, 1, 0, 1, 1 });
	checkMatchVector.push_back({ 0, 2, 2, 0, 1, 1 });
	checkMatchVector.push_back({ 2, 2, 0, 0, 1, 1 });
	checkMatchVector.push_back({ 0, 2, 2, 2, 1, 2 });
	checkMatchVector.push_back({ 0, 0, 2, 0, 1, 0 });
	checkMatchVector.push_back({ 0, 2, 0, 0, 0, 1 });
	checkMatchVector.push_back({ 2, 2, 2, 0, 2, 1 });
}

void AI::PlacePiece(int(*_gridArray)[3][3], Sprite _gridPieces[3][3], int* _gameState)
{
	try 
	{
		for (int i = 0; i < checkMatchVector.size(); i++)
			CheckSection(checkMatchVector[i], AI_PIECE, _gridArray, _gridPieces);

		for (int i = 0; i < checkMatchVector.size(); i++)
			CheckSection(checkMatchVector[i], PLAYER_PIECE, _gridArray, _gridPieces);

		CheckIfPieceIsEmpty(1, 1, _gridArray, _gridPieces);
		CheckIfPieceIsEmpty(0, 0, _gridArray, _gridPieces);
		CheckIfPieceIsEmpty(2, 0, _gridArray, _gridPieces);
		CheckIfPieceIsEmpty(2, 2, _gridArray, _gridPieces);
		CheckIfPieceIsEmpty(0, 2, _gridArray, _gridPieces);
		CheckIfPieceIsEmpty(0, 1, _gridArray, _gridPieces);
		CheckIfPieceIsEmpty(2, 1, _gridArray, _gridPieces);
		CheckIfPieceIsEmpty(1, 2, _gridArray, _gridPieces);
		CheckIfPieceIsEmpty(1, 0, _gridArray, _gridPieces);
	}
	catch (int _error)
	{

	}

	*_gameState = STATE_PLAYING;
}

void AI::CheckSection(array<int, 6> _array, int _piece, int(*_gridArray)[3][3], Sprite _gridPieces[3][3])
{
	if ((*_gridArray)[_array[0]][_array[1]] == _piece && (*_gridArray)[_array[2]][_array[3]] == _piece)
	{
		if ((*_gridArray)[_array[4]][_array[5]] == EMPTY_PIECE);
		{
			(*_gridArray)[_array[4]][_array[5]] = AI_PIECE;
			_gridPieces[_array[4]][_array[5]].setTexture(data->assets.GetTexture("O Piece"));
			_gridPieces[_array[4]][_array[5]].setColor(Color::White);
			throw -1;
		}
	}
}

void AI::CheckIfPieceIsEmpty(int _x1, int _y1, int(*_gridArray)[3][3], Sprite _gridPieces[3][3])
{
	if ((*_gridArray)[_x1][_y1] == EMPTY_PIECE)
	{
		(*_gridArray)[_x1][_y1] = AI_PIECE;
		_gridPieces[_x1][_y1].setTexture(data->assets.GetTexture("O Piece"));
		_gridPieces[_x1][_y1].setColor(Color::White);
		throw -2;
	}
}