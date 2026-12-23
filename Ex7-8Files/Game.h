#pragma once

#include "Board.h"
#include <string>

class Game
{
public:
    Game();
    int playMove(std::string move);
    std::string getBoardString();

private:
    Board _board;
    bool _isWhiteTurn;
    bool parsePos(std::string s, int& row, int& col);
};