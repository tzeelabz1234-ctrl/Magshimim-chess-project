#include "Pawn.h"
#include "Piece.h"
#include <iostream>

Pawn::Pawn(bool isWhite) : piece(isWhite)
{
}


bool Pawn::canMove(int row1, int col1, int row2, int col2)
{
	int direction = 1;
	if (getIsWhite())
	{
		direction = -1;
	}

	//moving a square forward
	if (col1 == col2 && row2 == row1 + direction)
	{
		return true;
	}

	//moving 2 squares forward on the first move
	if (col1 == col2 && _isFirstMove && row2 == row1 + 2 * direction)
	{
		return true;
	}

	//moving diagonally to capture a piece
	if (row2 == row1 + direction && (col2 == col1 + 1 || col2 == col1 - 1))
	{
		return true;
	}

	return false;
}