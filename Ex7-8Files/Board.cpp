#include "Board.h"
#include "Piece.h"
#include <iostream>

#define	MAX_SIZE 8

/*
This function initilizes the board
Input: none
Output: none
*/
Board::Board()
{
	int row = 0, col = 0;
	for (row = 0; row < MAX_SIZE; row++)
	{
		for (col = 0; col < MAX_SIZE; col++)
		{
			_grid[row][col] = nullptr;
		}
	}
}

/*
This function deletes the pieces from the board
Input: none
Output: none
*/
Board::~Board()
{
	int row = 0, col = 0;
	for (row = 0; row < MAX_SIZE; row++)
	{
		for (col = 0; col < MAX_SIZE; col++)
		{
			delete _grid[row][col];
			_grid[row][col] = nullptr;
		}
	}
}

/*
This function moves a piece from one position to another
Input: source row, source column, destination row, destination column, player's color
Output: move result code
*/
int Board::move(int row1, int col1, int row2, int col2, bool isWhite)
{
	//is both positions inside the board?
	if (row1 < 0 || row1 >= MAX_SIZE || col1 < 0 || col1 >= MAX_SIZE || row2 < 0 || row2 >= MAX_SIZE || col2 < 0 || col2 >= MAX_SIZE)
	{
		return 5;
	}

	Piece* piece = _grid[row1][col1];

	//is there a piece in the source square?
	if (piece == nullptr || piece->getIsWhite() != isWhite)
	{
		return 2;
	}

	//is there a piece of the same color in the destination square?
	if (_grid[row2][col2] != nullptr && _grid[row2][col2]->getIsWhite() == isWhite)
	{
		return 3;
	}

	//the source and destination are the same?
	if (row1 == row2 && col1 == col2)
	{
		return 7;
	}

	//the piece can move to the destination?
	if (!piece->canMove(row1, col1, row2, col2, _grid))
	{
		return 6;
	}

	// moving the piece
	Piece* capturedPiece = _grid[row2][col2];
	_grid[row2][col2] = piece;
	_grid[row1][col1] = nullptr;

	//is there a check?
	if (isCheck(isWhite))
	{
		_grid[row1][col1] = piece;
		_grid[row2][col2] = capturedPiece;
		return 4;
	}

	delete capturedPiece;
	return 0;
}

/*
This function checks if the given player's king is in check
Input: player's color
Output: true if the king is in check, false otherwise
*/
bool Board::isCheck(bool isWhite)
{
	int kingrow = -1, kingcol = -1, row = 0, col = 0;

	findKing(isWhite, kingrow, kingcol);

	if (kingrow == -1 || kingcol == -1)
	{
		return false;
	}

	//the opponent's piece can attack the king?
	for (row = 0; row < MAX_SIZE; row++)
	{
		for (col = 0; col < MAX_SIZE; col++)
		{
			Piece* piece = _grid[row][col];

			if (piece != nullptr && piece->getIsWhite() != isWhite)
			{
				if (piece->canMove(row, col, kingrow, kingcol, _grid))
				{
					return true;
				}
			}
		}
	}

	return false;
}

/*
This function finds the king of the given color
Input: player's color, reference to the king's row, reference to the king's column
Output: none
*/
void Board::findKing(bool isWhite, int& row, int& col)
{
	row = -1;
	col = -1;
	int r = 0, c = 0;

	for (r = 0; r < MAX_SIZE; r++)
	{
		for (c = 0; c < MAX_SIZE; c++)
		{
			Piece* piece =  _grid[r][c];

			if (piece != nullptr && piece->getIsWhite() == isWhite && piece->getType() == 'k')
			{
				row = r;
				col = c;
				return;
			}
		}
	}
}

/*
This function returns the piece at the given position
Input: row and column
Output: pointer to the piece, or nullptr if the position is invalid
*/
Piece* Board::getPiece(int row, int col)
{
	//the position is valid?
	if (row < 0 || row >= MAX_SIZE || col < 0 || col >= MAX_SIZE)
	{
		return nullptr;
	}

	return _grid[row][col];
}

/*
This function converts the board into a string
Input: none
Output: string representing the board
*/
std::string Board::getBoardString()
{
	int row = 0, col = 0;
	std::string boardString = "";

	//converting the board into a string
	for (row = 0; row < MAX_SIZE; row++)
	{
		for (col = 0; col < MAX_SIZE; col++)
		{
			if (_grid[row][col] == nullptr)
			{
				boardString += '#';
			}
			else
			{
				boardString += _grid[row][col]->getType();
			}
		}
	}
	return boardString;
}

/*
This function prints the board
Input: none
Output: none
*/
void Board::print()
{
	int row = 0, col = 0;

	for (row = 0; row < MAX_SIZE; row++)
	{
		for (col = 0; col < MAX_SIZE; col++)
		{
			if (_grid[row][col] == nullptr)
			{
				std::cout << "# ";
			}
			else
			{
				std::cout << _grid[row][col]->getType() << " ";
			}
		}

		std::cout << std::endl;
	}
}