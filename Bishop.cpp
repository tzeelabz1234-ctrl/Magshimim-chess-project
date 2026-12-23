#include "Bishop.h"
#include "Piece.h"
#include <string>

Bishop::Bishop(bool isWhite) : Piece(isWhite,'b')
{
}

/*
This function checks if the bishop can move to the requested position.
Input: source and destination coordinates and the board grid.
Output: true if the move is legal, otherwise false.
*/
bool Bishop::canMove(int row1, int col1, int row2, int col2, Piece* grid[8][8])
{
    int rowDiff = row2 - row1;
    int colDiff = col2 - col1;

    //is the move diagonal?
    if (rowDiff == 0 || colDiff == 0 || abs(rowDiff) != abs(colDiff))
    {
        return false;
    }

    int rowDirection;
    int colDirection;

    if (rowDiff > 0)
    {
        rowDirection = 1;
    }
    else
    {
        rowDirection = -1;
    }

    if (colDiff > 0)
    {
        colDirection = 1;
    }
    else
    {
        colDirection = -1;
    }

    int row = row1 + rowDirection;
    int col = col1 + colDirection;

    //there are pieces blocking the path?
    while (row != row2 && col != col2)
    {
        if (grid[row][col] != nullptr)
        {
            return false;
        }

        row += rowDirection;
        col += colDirection;
    }

    return true;
}