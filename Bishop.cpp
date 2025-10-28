#include "Bsai24043_Bishop.h"
#include "BSAI24043_board.h"

using namespace std;



Bishop::Bishop(bool white) : Piece(white ? 'B' : 'b', white)
{

}




bool Bishop::isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8])
{
    if (!Piece::isDiagonalMove(startRow, startCol, endRow, endCol))
        return false;

    if (!Piece::isDPathClear(startRow, startCol, endRow, endCol, grid))
        return false;

    if (grid[endRow][endCol] == nullptr || grid[endRow][endCol]->getIsWhite() != isWhite)
    {
        return true;
    }

    return false;
}