#pragma once
#include "BSAI24043_piece.h"

using namespace std;

class Bishop : virtual public Piece
{
public:
    Bishop(bool white);
    bool isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8]) override;
};