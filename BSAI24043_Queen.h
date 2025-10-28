#pragma once
#include "BSAI24043_Rook.h"
#include "Bsai24043_Bishop.h"

using namespace std;

class Queen : public Rook, public Bishop {
public:
    Queen(bool white);
    bool isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8]) override;
};