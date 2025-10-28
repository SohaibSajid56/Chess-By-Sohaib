#include "BSAI24043_Rook.h"
#include "BSAI24043_board.h"

using namespace std;


Rook::Rook(bool white) : Piece(white ? 'R' : 'r', white)
{

}


bool Rook::isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8])
{
    
    if (!Piece::isHorizontalMove(startRow, startCol, endRow, endCol) &&
        !Piece::isVerticalMove(startRow, startCol, endRow, endCol))
    {
        return false;
    }

    if (Piece::isHorizontalMove(startRow, startCol, endRow, endCol))
    {
        if (!Piece::isHPathClear(startRow, startCol, endRow, endCol, grid))
        {
            return false;
        }
    }
    else 
    {
        if (!Piece::isVPathClear(startRow, startCol, endRow, endCol, grid))
        {
            return false;
        }
    }

    if (grid[endRow][endCol] == nullptr || grid[endRow][endCol]->getIsWhite() != isWhite)
    {
        return true;
    }

    return false;
}