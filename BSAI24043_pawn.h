#pragma once
#include "BSAI24043_piece.h"

using namespace std;

class Pawn : public Piece {
public:
    Pawn(bool white) : Piece(white ? 'P' : 'p', white) {}
    bool isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8]) override;
};