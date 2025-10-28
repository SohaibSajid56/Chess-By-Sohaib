#include "BSAI24043_Knight.h"
#include "BSAI24043_board.h"

using namespace std;

Knight::Knight(bool white) : Piece(white ? 'N' : 'n', white)
{

}


bool Knight::isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8])
{
    int rowDiff = abs(endRow - startRow);
    int colDiff = abs(endCol - startCol);

    if ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2))
    {
        if (grid[endRow][endCol] == nullptr || grid[endRow][endCol]->getIsWhite() != isWhite)
        {
            return true;
        }
    }
    return false;
}