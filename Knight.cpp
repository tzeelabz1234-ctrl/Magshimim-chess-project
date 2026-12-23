#include "Knight.h"
#include "Piece.h"
#include <iostream>
#include <string>

Knight::Knight(bool isWhite) : piece(isWhite)
{
}

bool Knight::canMove(int row1, int col1, int row2, int col2)
{
	int rowDiff = std::abs(row2 - row1), colDiff = std::abs(col2 - col1);

	return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
}