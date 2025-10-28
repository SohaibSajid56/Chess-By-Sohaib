#include "BSAI24043_pawn.h"
#include "BSAI24043_board.h"

using namespace std;

bool Pawn::isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8]) {
    int rowDiff = endRow - startRow;
    int colDiff = abs(endCol - startCol);

    if (isWhite)
    {

        if (colDiff == 0)
        {
            if (rowDiff == 1 && grid[endRow][endCol] == nullptr)
                return true;
            if (startRow == 1 && rowDiff == 2 && grid[2][startCol] == nullptr && grid[3][startCol] == nullptr)
                return true;
        }
        else if (colDiff == 1 && rowDiff == 1)
        {
            if (grid[endRow][endCol] != nullptr && !grid[endRow][endCol]->getIsWhite())
                return true;
        }
    }
    else
    {
        if (colDiff == 0)
        {
            if (rowDiff == -1 && grid[endRow][endCol] == nullptr)
                return true;
            if (startRow == 6 && rowDiff == -2 && grid[5][startCol] == nullptr && grid[4][startCol] == nullptr)
                return true;
        }
        else if (colDiff == 1 && rowDiff == -1)
        {
            if (grid[endRow][endCol] != nullptr && grid[endRow][endCol]->getIsWhite())
                return true;
        }
    }
    return false;
}