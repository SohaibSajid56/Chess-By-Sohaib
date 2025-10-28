#include "BSAI24043_King.h"
#include "BSAI24043_board.h"

using namespace std;

King::King(bool white) : Piece(white ? 'K' : 'k', white)
{

}



bool King::isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8])
{
    int rowDiff = abs(endRow - startRow);
    int colDiff = abs(endCol - startCol);

    if (rowDiff <= 1 && colDiff <= 1 && !(rowDiff == 0 && colDiff == 0))
    {
        if (grid[endRow][endCol] == nullptr ||
            grid[endRow][endCol]->getIsWhite() != isWhite) 
        {

            Piece* temp = grid[endRow][endCol];
            grid[endRow][endCol] = this;
            grid[startRow][startCol] = nullptr;

            bool isSafe = true;
            for (int r = 0; r < 8 && isSafe; r++)
            {
                for (int c = 0; c < 8 && isSafe; c++) 
                {
                    Piece* piece = grid[r][c];
                    if (piece != nullptr && piece->getIsWhite() != isWhite)
                    {
                        if (piece->isValidMove(r, c, endRow, endCol, grid)) 
                        {
                            isSafe = false;
                        }
                    }
                }
            }

            grid[startRow][startCol] = this;
            grid[endRow][endCol] = temp;

            return isSafe;
        }
    }
    return false;
}