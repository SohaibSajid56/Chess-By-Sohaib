#pragma once
#include "BSAI24043_piece.h"
#include <conio.h>
#include <vector>
#include <raylib.h>
#include"BSAI24043_Header.h"
#include"BSAI24043_board.h"
using namespace std;

class Board {

    Piece* grid[8][8];

    int turnCount;
    void drawPiece(int row, int col, Piece* piece);
    Texture2D boardTexture;
    Texture2D pieceTextures[2][6];

    Texture2D whitePawn, blackPawn;
    Texture2D whiteRook, blackRook;
    Texture2D whiteKnight, blackKnight;
    Texture2D whiteBishop, blackBishop;
    Texture2D whiteQueen, blackQueen;
    Texture2D whiteKing, blackKing;

    bool promotionActive = false;
    int promotionRow = -1;
    int promotionCol = -1;
    //Texture2D promotionTextures[4];

public:
    Board();
    ~Board();
    const int squareSize = 90;


    void loadTextures();
   
    void PawnProm(int endrow, int endcol);

   // void displayXMarks(const vector<Position>& moves);
    void Highlight(const vector<Position>& moves);
    //void Lowlight(const vector<Position>& moves);
    vector<Position> getLegalMoves(int row, int col);
  /*  void gotoRowCol(int rpos, int cpos);
    void color(int k);
    void getRowColbyLeftClick(int& rpos, int& cpos);*/
    void init(bool isLoad);
    void display();
    bool movePiece(int startRow, int startCol, int endRow, int endCol);
    int getTurnCount() const;
    bool isCheckmate(bool forWhite);
    void handlePromotion(int row,int col);
    bool checkForPromotion(int row, int col);
    bool isPromotionActive() const;

    void incrementTurn();
    Piece* getPiece(int row, int col);
    void clearPiece(int row, int col);
    void drawBoard();
    void setPiece(int row, int col, Piece* piece);
    //void makeCircle(int row, int col);
   // void clearCircle(int row, int col);
    void displayCheckmate(bool forWhite);
    void displayGameEnd(bool forWhite, bool isCheckmate);
    bool KingInCheck(int startRow, int startCol, int endRow, int endCol);
    void save() const;
    Position findKing(bool isWhite) ;
    bool isUnderAttack(int row, int col, bool byWhite);
    bool isStalemate(bool forWhite);
    bool isCheck(bool forWhite);
    bool isMoveValidInCheck(int startRow, int startCol, int endRow, int endCol, bool isWhite);
    vector<Position> getValidMovesInCheck(int row, int col, bool isWhite);
};