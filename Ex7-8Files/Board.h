#pragma once
#include <string>
class Piece;

class Board
{
public:
	Board();
	~Board();
	int move(int row1, int col1, int row2, int col2, bool isWhite);
	bool isCheck(bool isWhite);
	void findKing(bool isWhite, int& row, int& col);
	Piece* getPiece(int row, int col);
	std::string getBoardString();
	void print();

private:
	Piece* _grid[8][8];
};