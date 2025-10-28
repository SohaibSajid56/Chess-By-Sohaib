#include "BSAI24043_piece.h"
#include<math.h>

using namespace std;

Piece::Piece(char t, bool white) : type(t), isWhite(white)
{

}



char Piece::getType() const
{
	return type;
}



bool Piece::getIsWhite() const
{
	return isWhite;
}



bool Piece::isHorizontalMove(int startRow, int startCol, int endRow, int endCol)
{
    return startRow == endRow;
}



bool Piece::isVerticalMove(int startRow, int startCol, int endRow, int endCol)
{
    return startCol == endCol;
}



bool Piece::isDiagonalMove(int startRow, int startCol, int endRow, int endCol)
{
    return abs(startRow - endRow) == abs(startCol - endCol);
}



bool Piece::isHPathClear(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8])
{
    int C1, C2;
    if (startCol < endCol)
    {
        C1 = startCol + 1;
        C2 = endCol - 1;
    }
    else
    {
        C1 = endCol + 1;
        C2 = startCol - 1;
    }

    for (int i = C1; i <= C2; i++)
    {
        if (grid[startRow][i] != nullptr)
        {
            return false;
        }
    }
    return true;
}



bool Piece::isVPathClear(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8])
{
    int R1, R2;
    if (startRow < endRow)
    {
        R1 = startRow + 1;
        R2 = endRow - 1;
    }
    else {
        R1 = endRow + 1;
        R2 = startRow - 1;
    }

    for (int i = R1; i <= R2; i++)
    {
        if (grid[i][startCol] != nullptr)
        {
            return false;
        }
    }
    return true;
}



bool Piece::isDPathClear(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8])
{
    int rp = (endRow > startRow) ? 1 : -1;
    int cp = (endCol > startCol) ? 1 : -1;

    int row = startRow + rp;
    int col = startCol + cp;

    while (row != endRow && col != endCol)
    {
        if (grid[row][col] != nullptr)
        {
            return false;
        }
        row += rp;
        col += cp;
    }
    return true;
}