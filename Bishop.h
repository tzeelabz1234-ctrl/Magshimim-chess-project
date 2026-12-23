#pragma once

#include "Piece.h"

class Bishop : public Piece
{
public:
    Bishop(bool isWhite);
    bool canMove(int row1, int col1, int row2, int col2, Piece* grid[8][8]);
};