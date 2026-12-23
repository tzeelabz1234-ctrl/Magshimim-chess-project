#pragma once

#include "Piece.h"
#include <string>

class Pawn : public Piece
{
public:
    Pawn(bool isWhite);
    bool canMove(int row1, int col1, int row2, int col2);

private:
    bool _isFirstMove;
};