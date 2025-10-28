#include "raylib.h"
#include "BSAI24043_board.h"
#include "BSAI24043_player.h"

const int SW = 800;
const int SH = 800;

int main()
{

    Texture2D Load = LoadTexture("A1.png");

    InitWindow(SW, SH, "CHESS BY SOHAIB");
    SetTargetFPS(60);

    Board board;
    board.loadTextures();  

    Player white(true);
    Player black(false);

    bool sMode = true;
    bool puchlia = true;

    while (puchlia)
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTexture(Load, 0, 0, WHITE);
        DrawText("SELECT MODE",  SW, SH, 30, LIGHTGRAY);
        DrawText("--------------- S _ Start new Game -----------", SW / 2 - 250 - 100, SH / 2 - 180, 30, GREEN);
        DrawText("--------------- L _ Load game -----------------", SW / 2 - 250 - 100, SH / 2 - 100, 30, GOLD);
        DrawText("--------------- E _ EXIT ----------------------", SW / 2 - 250 - 100, SH / 2 - 20, 30, RED);

        EndDrawing();

        if (IsKeyPressed(KEY_L))
        {
            sMode = true;
            puchlia = false;
        }
        else if (IsKeyPressed(KEY_S))
        {
            sMode = false;
            puchlia = false;
        }
        else if (IsKeyPressed(KEY_E))
        {
            return 0;
        }
    }
    UnloadTexture(Load);


    board.init(sMode);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        board.display();  

        DrawText(board.getTurnCount() % 2 == 0 ? "Black's Turn" : "White's Turn", 370, 775, 20, BLUE);

            if (board.getTurnCount() % 2 == 1)
                white.makeMove(board, board.squareSize);
            else
                black.makeMove(board, board.squareSize);

            board.save();
        EndDrawing();
    }

    //board.unloadTextures();  
    CloseWindow();
    return 0;
}
