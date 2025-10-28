#pragma once

using namespace std;

class Piece {
protected:
    char type;
    bool isWhite;


    bool isHorizontalMove(int startRow, int startCol, int endRow, int endCol);
    bool isVerticalMove(int startRow, int startCol, int endRow, int endCol);
    bool isDiagonalMove(int startRow, int startCol, int endRow, int endCol);
    bool isHPathClear(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8]);
    bool isVPathClear(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8]);
    bool isDPathClear(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8]);
public:
    

    Piece(char t, bool white);
    virtual ~Piece() {}
    char getType() const;
    bool getIsWhite() const;
    virtual bool isValidMove(int startRow, int startCol, int endRow, int endCol, Piece* grid[8][8]) = 0;
};