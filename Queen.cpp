#include "BSAI24043_Queen.h"
#include "BSAI24043_board.h"

using namespace std;


Queen::Queen(bool white) : Piece(white ? 'Q' : 'q', white), Rook(white), Bishop(white) 
{

}



bool Queen::isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8])
{

    if (Rook::isValidMove(startRow, startCol, endRow, endCol, grid))
    {
        return true;
    }
    return Bishop::isValidMove(startRow, startCol, endRow, endCol, grid);
}