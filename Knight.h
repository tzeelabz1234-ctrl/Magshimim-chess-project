#pragma once

#include "Piece.h"

class Knight : public Piece
{
public:
    Knight(bool isWhite);
    bool canMove(int row1, int col1, int row2, int col2);
};