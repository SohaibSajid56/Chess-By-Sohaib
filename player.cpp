#include "BSAI24043_player.h"
#include "BSAI24043_board.h"
#include <iostream>
#include<vector>

using namespace std;



Player::Player(bool white) : isWhite(white)
{

}

bool Player::getIsWhite() const
{
    return isWhite;
}



void Player::makeMove(Board& board, int squareSize)
{


    if (board.isCheckmate(isWhite)) 
    {
        board.displayGameEnd(isWhite, true);
        return;
    }

    if (board.isStalemate(isWhite)) 
    {
        board.displayGameEnd(isWhite, false);
        return;
    }

    if (board.isCheck(isWhite))
    {
        DrawText("King is in CHECK",  400 , 780, 30, RED);

    }


    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        Vector2 mousePos = GetMousePosition();
        int row = (int)(mousePos.y / squareSize);
        int col = (int)(mousePos.x / squareSize);

        board.PawnProm(row, col);
        if (isSelecting) 
        {
            Piece* piece = board.getPiece(row, col);

            if (piece != nullptr && piece->getIsWhite() == isWhite) 
            {
                legalMoves = board.getLegalMoves(row, col);

                if (!legalMoves.empty()) 
                {
                    selectedRow = row;
                    selectedCol = col;
                    isSelecting = false;
                }

            }
        }


        else 
        {
            bool validMove = false;
            for (auto move : legalMoves) 
            {
                if (move.row == row && move.col == col &&
                    !board.KingInCheck(selectedRow, selectedCol, row, col)) 
                {
                    validMove = true;
                    break;
                }
            }

            if (validMove && board.movePiece(selectedRow, selectedCol, row, col))
            {               
                board.incrementTurn();                
            }



            isSelecting = true;
            selectedRow = -1;
            selectedCol = -1;

            legalMoves.clear();
        }
    }

    if (!isSelecting && selectedRow != -1) 
    {
        board.Highlight(legalMoves);
    }

}

