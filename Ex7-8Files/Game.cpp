#include "Game.h"

/*
This function initializes the game
Input: none
Output: none
*/
Game::Game()
{
    _isWhiteTurn = true;
}

/*
This function checks and plays a player's move
Input: move string containing the source and destination positions
Output: move result code
*/
int Game::playMove(std::string move)
{
    int row1 = 0, col1 = 0, row2 = 0, col2 = 0;
    
    //is the move string has the correct length?
    if (move.length() != 4)
    {
        return 5;
    }

    // parseing the source and destination positions.
    if (!parsePos(move.substr(0, 2), row1, col1) || !parsePos(move.substr(2, 2), row2, col2))
    {
        return 5;
    }
    
    // playing the move.
    int result = _board.move(row1, col1, row2, col2, _isWhiteTurn);

    // changeing the turn only if the move was successful.
    if (result == 0)
    {
        _isWhiteTurn = !_isWhiteTurn;

        //is the opponent's king is in check?
        if (_board.isCheck(_isWhiteTurn))
        {
            return 1;
        }
    }

    return result;
}

/*
This function returns the current board as a string
Input: none
Output: string representing the board
*/
std::string Game::getBoardString()
{
    return _board.getBoardString();
}

/*
This function converts a chess position into board indexes
Input: position string, reference to row, reference to column
Output: true if the position is valid, false otherwise
*/
bool Game::parsePos(std::string s, int& row, int& col)
{
    //is the position contains exactly two characters?
    if (s.length() != 2)
    {
        return false;
    }

    //is the position contains a valid column and row?
    if (s[0] < 'a' || s[0] > 'h' || s[1] < '1' || s[1] > '8')
    {
        return false;
    }

    //converting chess coordinates into board indexes
    col = s[0] - 'a';
    row = '8' - s[1];

    return true;
}
