#pragma once
#include "BSAI24043_piece.h"

using namespace std;

class Knight : public Piece {
public:
    Knight(bool white);
    bool isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8]) override;
};