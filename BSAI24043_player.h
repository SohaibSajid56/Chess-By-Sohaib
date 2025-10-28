#pragma once
#include "BSAI24043_board.h"
#include"raylib.h"
using namespace std;

class Player {
private:
    bool isWhite;
    bool isSelecting = true;
    int selectedRow = -1;
    int selectedCol = -1;
    vector<Position> legalMoves;



public:
    Player(bool white);
    bool getIsWhite() const;
    void makeMove(Board& board,  int squareSize);


};