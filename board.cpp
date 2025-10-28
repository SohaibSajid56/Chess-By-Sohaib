#include "BSAI24043_board.h"
#include "BSAI24043_pawn.h"
#include "BSAI24043_Rook.h"
#include "BSAI24043_Knight.h"
#include "Bsai24043_Bishop.h"
#include "BSAI24043_Queen.h"
#include "BSAI24043_King.h"
#include<iostream>
#include <fstream>


using namespace std;



//void Board::gotoRowCol(int rpos, int cpos) {
//    COORD scrn;
//    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
//    scrn.X = cpos;
//    scrn.Y = rpos;
//    SetConsoleCursorPosition(hOutput, scrn);
//}
//
//void Board::color(int k) {
//    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
//    SetConsoleTextAttribute(hConsole, k);
//}
//
//void Board::getRowColbyLeftClick(int& rpos, int& cpos) {
//    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
//    DWORD Events;
//    INPUT_RECORD InputRecord;
//    SetConsoleMode(hInput, ENABLE_PROCESSED_INPUT | ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS);
//
//    do {
//        ReadConsoleInput(hInput, &InputRecord, 1, &Events);
//        if (InputRecord.Event.MouseEvent.dwButtonState == FROM_LEFT_1ST_BUTTON_PRESSED) {
//            cpos = InputRecord.Event.MouseEvent.dwMousePosition.X / 8;
//            rpos = InputRecord.Event.MouseEvent.dwMousePosition.Y / 5;
//            break;
//        }
//    } while (true);
//}





int Board::getTurnCount() const
{
    return turnCount;
}



Piece* Board::getPiece(int row, int col)
{

    return grid[row][col];
}



Board::Board() : turnCount(1)
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            grid[i][j] = nullptr;
        }
    }
}



Board::~Board()
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            delete grid[i][j];
        }
    }
}



void Board::Highlight(const vector<Position>& moves) 
{
    for (int i = 0; i < moves.size(); i++) 
    {
        int row = moves[i].row;
        int col = moves[i].col;
        int x = col * squareSize + 30;
        int y = row * squareSize + 30;

        DrawRectangle(x, y, squareSize - 30, squareSize - 30, Color{ 0, 255, 0, 100 });
    }

}


//void Board::displayXMarks(const vector<Position>& moves)
//{
//    //color(4); 
//    for (const auto& pos : moves)
//    {
//        drawPiece(pos.row, pos.col, 'X');
//    }
//    //color(7); 
//}



//void Board::Lowlight(const vector<Position>& moves)
//{
//    for (const auto& pos : moves)
//    {
//        if (grid[pos.row][pos.col] == nullptr)
//        {
//            drawPiece(pos.row, pos.col, '-');
//        }
//        else
//        {
//            drawPiece(pos.row, pos.col, grid[pos.row][pos.col]->getType());
//        }
//    }
//}


vector<Position> Board::getLegalMoves(int row, int col) 
{
    vector<Position> legalMoves;
    if (!grid[row][col]) 
        return legalMoves;

    for (int r = 0; r < 8; r++) 
    {
        for (int c = 0; c < 8; c++) 
        {
            if (grid[row][col]->isValidMove(row, col, r, c, grid) &&
                !KingInCheck(row, col, r, c)) 
            {
                legalMoves.emplace_back(r, c);
            }
        }
    }

    return legalMoves;
}



void Board::PawnProm(int row, int col) 
{
    if (promotionActive) 
    {
        handlePromotion(row, col);
    }
    else
    {
        checkForPromotion(row, col);
    }
}




void Board::handlePromotion(int, int)
{
    if (!promotionActive)
        return;

    whiteRook = LoadTexture("rook-W.png");
    blackRook = LoadTexture("rook-B.png");

    whiteKnight = LoadTexture("knight-W.png");
    blackKnight = LoadTexture("knight-B.png");

    whiteBishop = LoadTexture("bishop-W.png");
    blackBishop = LoadTexture("bishop-B.png");

    whiteQueen = LoadTexture("queen-W.png");
    blackQueen = LoadTexture("queen-B.png");

    int menuX = promotionCol * squareSize;
    int menuY = promotionRow * squareSize;


    bool isWhite = getPiece(promotionRow, promotionCol)->getIsWhite();

    DrawText("Enter Your Choise : R, Q, N, B", 1, 769, 20, LIGHTGRAY);

    Piece* newPiece = nullptr;
    if (IsKeyPressed(KEY_Q))
        newPiece = new Queen(isWhite);
    else if
        (IsKeyPressed(KEY_R)) 
        newPiece = new Rook(isWhite);
    else if 
        (IsKeyPressed(KEY_B))
        newPiece = new Bishop(isWhite);
    else if 
        (IsKeyPressed(KEY_N)) 
        newPiece = new Knight(isWhite);

    if (newPiece != nullptr)
    {
        delete grid[promotionRow][promotionCol];
        grid[promotionRow][promotionCol] = newPiece;

        promotionActive = false;
        promotionRow = -1;
        promotionCol = -1;
    }
}





void Board::init(bool isLoad)
{
    if (!isLoad)
    {
        for (int col = 0; col < 8; col++)
        {
            grid[1][col] = new Pawn(true);
            grid[6][col] = new Pawn(false);
        }

        grid[0][0] = new Rook(true);
        grid[0][1] = new Knight(true);
        grid[0][2] = new Bishop(true);
        grid[0][3] = new Queen(true);
        grid[0][4] = new King(true);
        grid[0][5] = new Bishop(true);
        grid[0][6] = new Knight(true);
        grid[0][7] = new Rook(true);

        grid[7][0] = new Rook(false);
        grid[7][1] = new Knight(false);
        grid[7][2] = new Bishop(false);
        grid[7][3] = new Queen(false);
        grid[7][4] = new King(false);
        grid[7][5] = new Bishop(false);
        grid[7][6] = new Knight(false);
        grid[7][7] = new Rook(false);
    }
    else
    {
        ifstream rdr("File.txt");
        if (!rdr)
        {
            cout << "File not founded: ";
            return;
        }

        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                delete grid[i][j];
                grid[i][j] = nullptr;
            }
        }

        char turn;
        rdr >> turn;
        turnCount = (turn == 'W') ? 2 : 1;

        for (int row = 0; row < 8; row++)
        {
            string line;
            rdr >> line;
            if (line.length() != 8)
            {
                rdr.close();
                init(false);
                return;
            }

            for (int col = 0; col < 8; col++)
            {
                char pieceChar = line[col];
                if (pieceChar == '-')
                {
                    grid[row][col] = nullptr;
                }
                else
                {
                    bool isWhite = isupper(pieceChar);
                    pieceChar = toupper(pieceChar);

                    switch (pieceChar)
                    {
                    case 'P':
                        grid[row][col] = new Pawn(isWhite);
                        break;
                    case 'R':
                        grid[row][col] = new Rook(isWhite);
                        break;
                    case 'N':
                        grid[row][col] = new Knight(isWhite);
                        break;
                    case 'B':
                        grid[row][col] = new Bishop(isWhite);
                        break;
                    case 'Q':
                        grid[row][col] = new Queen(isWhite);
                        break;
                    case 'K':
                        grid[row][col] = new King(isWhite);
                        break;
                    default:
                        grid[row][col] = nullptr;
                        break;
                    }
                }
            }
        }
        rdr.close();
    }
}




void Board::drawPiece(int row, int col, Piece* piece)
{
    int pieceSize = 60;
    int offset = (squareSize - pieceSize) / 2;
    

    int xPos = col * squareSize + offset;
    int yPos = row * squareSize + offset + 20;
    if (!piece->getIsWhite())
    {
        yPos = row * squareSize + offset + 10;
    }

    if (piece != nullptr) 
    {
        Texture2D* tex = nullptr;
        char type = piece->getType();

        switch (type) 
        {
        case 'P': 
            tex = &whitePawn; 
            break;
        case 'p': 
            tex = &blackPawn;
            break;
        case 'R': 
            tex = &whiteRook;
            break;
        case 'r': tex = &blackRook;
            break;
        case 'N':
            tex = &whiteKnight;
            break;
        case 'n':
            tex = &blackKnight;
            break;
        case 'B':
            tex = &whiteBishop;
            break;
        case 'b': 
            tex = &blackBishop;
            break;

        case 'Q':
            tex = &whiteQueen; 
            break;
        case 'q':
            tex = &blackQueen; 
            break;
        case 'K':
            tex = &whiteKing; 
            break;
        case 'k':
            tex = &blackKing;
            break;
        }

        if (tex != nullptr) 
        {
            DrawTexturePro(
                *tex,
                { 0.0f, 0.0f, (float)tex->width, (float)tex->height },
                { (float)xPos, (float)yPos, (float)pieceSize, (float)pieceSize },
                { 0, 0 },
                0.0f,
                RAYWHITE
            );
        }
    }
}




void Board::loadTextures()
{

    whitePawn = LoadTexture("pawn-W.png");
    blackPawn = LoadTexture("pawn-B.png");

    whiteRook = LoadTexture("rook-W.png");
    blackRook = LoadTexture("rook-B.png");

    whiteKnight = LoadTexture("knight-W.png");
    blackKnight = LoadTexture("knight-B.png");

    whiteBishop = LoadTexture("bishop-W.png");
    blackBishop = LoadTexture("bishop-B.png");

    whiteQueen = LoadTexture("queen-W.png");
    blackQueen = LoadTexture("queen-B.png");

    whiteKing = LoadTexture("king-W.png");
    blackKing = LoadTexture("king-B.png");


    boardTexture = LoadTexture("board5.png");



}




void Board::display()
{
    drawBoard(); 

    for (int i = 0; i < 8; i++) 
    {
        for (int j = 0; j < 8; j++) 
        {
            if (grid[i][j] != nullptr)
                drawPiece(i, j, grid[i][j]); 
        }
    }
    if (promotionActive) 
    {
        handlePromotion(-1, -1); 
    }
}





void Board::save() const
{
    ofstream rdr("File.txt");

    if (rdr)
    {
        if (turnCount % 2 == 0)
        {
            rdr << 'W' << endl;
        }

        else
        {
            rdr << 'B' << endl;
        }

        for (int row = 0; row < 8; row++)
        {
            for (int col = 0; col < 8; col++)
            {
                if (grid[row][col] != nullptr)
                {
                    char pieceType = grid[row][col]->getType();
                    rdr << pieceType;
                }

                else
                {
                    rdr << "-";
                }
            }
            rdr << endl;
        }

        rdr.close();
    }
}






bool Board::movePiece(int startRow, int startCol, int endRow, int endCol)
{
    if (startRow < 0 || startRow >= 8 || startCol < 0 || startCol >= 8 ||
        endRow < 0 || endRow >= 8 || endCol < 0 || endCol >= 8)
    {
        return false;
    }

    Piece* piece = grid[startRow][startCol];
    if (!piece) 
        return false;


    if (!piece->isValidMove(startRow, startCol, endRow, endCol, grid))
    {
        return false;
    }

    if (grid[endRow][endCol] && grid[endRow][endCol]->getIsWhite() == piece->getIsWhite())
    {
        return false;
    }

    if (KingInCheck(startRow, startCol, endRow, endCol))
    {
        return false;
    }



    delete grid[endRow][endCol]; 
    grid[endRow][endCol] = piece;
    grid[startRow][startCol] = nullptr;

    checkForPromotion(endRow, endCol);


    return true;
}




bool Board::checkForPromotion(int row, int col) 
{
    Piece* piece = getPiece(row, col);
    if (piece != nullptr && (piece->getType() == 'p' || piece->getType() == 'P')) 
    {
        if (piece->getIsWhite() && row == 7) 
        {
            promotionActive = true;
            promotionRow = row;
            promotionCol = col;
            return true;
        }
        else if (!piece->getIsWhite() && row == 0) 
        {
            promotionActive = true;
            promotionRow = row;
            promotionCol = col;
            return true;
        }
    }
    return false;
}





//void Board::makeCircle(int row, int col)
//{
//    int H = 5, W = 8;
//    char sym = -37;
//   // color(4);
//
//   // gotoRowCol(row * H + H / 2 - 1, col * W + W / 2 - 1);
//    cout << sym;
//    gotoRowCol(row * H + H / 2 - 1, col * W + W / 2);
//    cout << sym;
//    gotoRowCol(row * H + H / 2 - 1, col * W + W / 2 + 1);
//    cout << sym;
//
//    gotoRowCol(row * H + H / 2, col * W + W / 2 - 1);
//    cout << sym;
//    gotoRowCol(row * H + H / 2, col * W + W / 2 + 1);
//    cout << sym;
//
//    gotoRowCol(row * H + H / 2 + 1, col * W + W / 2 - 1);
//    cout << sym;
//    gotoRowCol(row * H + H / 2 + 1, col * W + W / 2);
//    cout << sym;
//    gotoRowCol(row * H + H / 2 + 1, col * W + W / 2 + 1);
//    cout << sym;
//    color(7);
//}



//void Board::clearCircle(int row, int col)
//{
//    int H = 5, W = 8;
//
//    gotoRowCol(row * H + H / 2 - 1, col * W + W / 2 - 1);
//    cout << " ";
//    gotoRowCol(row * H + H / 2 - 1, col * W + W / 2);
//    cout << " ";
//    gotoRowCol(row * H + H / 2 - 1, col * W + W / 2 + 1);
//    cout << " ";
//
//    gotoRowCol(row * H + H / 2, col * W + W / 2 - 1);
//    cout << " ";
//    gotoRowCol(row * H + H / 2, col * W + W / 2 + 1);
//    cout << " ";
//
//    gotoRowCol(row * H + H / 2 + 1, col * W + W / 2 - 1);
//    cout << " ";
//    gotoRowCol(row * H + H / 2 + 1, col * W + W / 2);
//    cout << " ";
//    gotoRowCol(row * H + H / 2 + 1, col * W + W / 2 + 1);
//    cout << " ";
//}



Position Board::findKing(bool isWhite) 
{
    for (int row = 0; row < 8; row++) 
    {
        for (int col = 0; col < 8; col++)
        {
            Piece* piece = grid[row][col];
            if (piece != nullptr &&
                toupper(piece->getType()) == 'K' &&
                piece->getIsWhite() == isWhite) 
            {
                return Position(row, col);
            }
        }
    }
    return Position(-1, -1); 
}


bool Board::isMoveValidInCheck(int startRow, int startCol, int endRow, int endCol, bool isWhite)
{
    Piece* temp = grid[endRow][endCol];
    grid[endRow][endCol] = grid[startRow][startCol];
    grid[startRow][startCol] = nullptr;

    bool stillInCheck = isCheck(isWhite);

    grid[startRow][startCol] = grid[endRow][endCol];
    grid[endRow][endCol] = temp;

    return !stillInCheck;
}


vector<Position> Board::getValidMovesInCheck(int row, int col, bool isWhite)
{
    vector<Position> validMoves;
    if (!grid[row][col] || grid[row][col]->getIsWhite() != isWhite)
        return validMoves;

    vector<Position> allMoves = getLegalMoves(row, col);
    for (const auto& move : allMoves)
    {
        if (!KingInCheck(row, col, move.row, move.col))
        {
            validMoves.push_back(move);
        }
    }
    return validMoves;
}



void Board::displayGameEnd(bool forWhite, bool isCheckmate)
{
    const char* message = nullptr;

    if (isCheckmate) 
    {
        message = forWhite ? "CHECKMATE! WHITE WINS!" : "CHECKMATE! BLACK WINS!";
    }
    else 
    {
        message = "STALEMATE! Game ends in a draw.";
    }

    int textWidth = MeasureText(message, 30);
    DrawText(message, (GetScreenWidth() - textWidth) / 2, 400, 30, RED);

    if (isCheckmate)
    {
        Position kingPos = findKing(forWhite);
        if (kingPos.row != -1) 
        {
            DrawRectangle(kingPos.col * squareSize + 50, kingPos.row * squareSize, squareSize - 10, squareSize - 20, RED);

            drawPiece(kingPos.row, kingPos.col, grid[kingPos.row][kingPos.col]);
        }
    }
}




bool Board::isCheckmate(bool forWhite) 
{
    if (!isCheck(forWhite))
        return false; 

    for (int r = 0; r < 8; r++) 
    {
        for (int c = 0; c < 8; c++) 
        {
            Piece* piece = grid[r][c];
            if (piece && piece->getIsWhite() == forWhite) 
            {
                vector<Position> moves = getValidMovesInCheck(r, c, forWhite);
                if (!moves.empty()) 
                {
                    return false; 
                }
            }
        }
    }
    return true; 
}



bool Board::isStalemate(bool forWhite)
{
    if (isCheck(forWhite)) 
        return false; 

    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++) 
        {
            Piece* piece = grid[r][c];
            if (piece && piece->getIsWhite() == forWhite)
            {
                vector<Position> moves = getLegalMoves(r, c);
                if (!moves.empty())
                {
                    return false; 
                }
            }
        }
    }
    return true; 
}




void Board::displayCheckmate(bool forWhite) 
{
    //color(12); 
    //gotoRowCol(52, 0);
    cout << "CHECKMATE! " << (forWhite ? "WHITE" : "BLACK") << " LOSES!";
    //color(7);
}



bool Board::KingInCheck(int startRow, int startCol, int endRow, int endCol)
{
    Piece* piece = grid[startRow][startCol];
    if (!piece)
        return false;

    bool isWhite = piece->getIsWhite();

    Piece* temp = grid[endRow][endCol];
    grid[endRow][endCol] = piece;
    grid[startRow][startCol] = nullptr;

    bool inCheck = isCheck(isWhite);

    grid[startRow][startCol] = piece;
    grid[endRow][endCol] = temp;

    return inCheck;
}




bool Board::isUnderAttack(int row, int col, bool byWhite) 
{
    for (int r = 0; r < 8; r++) 
    {
        for (int c = 0; c < 8; c++) 
        {
            Piece* piece = grid[r][c];
            if (piece != nullptr &&
                piece->getIsWhite() == byWhite &&
                piece->isValidMove(r, c, row, col, grid)) 
            {
                return true;
            }
        }
    }
    return false;
}




bool Board::isCheck(bool forWhite) 
{
    Position kingPos = findKing(forWhite);
    if (kingPos.row == -1)
        return false; 
    return isUnderAttack(kingPos.row, kingPos.col, !forWhite);
}




void Board::drawBoard()
{
    DrawTexturePro(
        boardTexture,
        { 0, 0, (float)boardTexture.width, (float)boardTexture.height }, 
        { -30, 0, 800, 800 },
        { 0, 0 },
        0.0f,          
        RAYWHITE  
    );
    
}



bool Board::isPromotionActive() const 
{
    return promotionActive;
}




void Board::incrementTurn()
{
    turnCount++;
}


void Board::clearPiece(int row, int col)
{
    grid[row][col] = nullptr;
}



void Board::setPiece(int row, int col, Piece* piece)
{
    grid[row][col] = piece;
}


