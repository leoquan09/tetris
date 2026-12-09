#include "raylib.h"
#include "pieceConfigs.h"
#include <array>

void drawPiece(int rotation, int gridX, int gridY, const piece_configs::t_piece& piece);

int main() {
    InitWindow(400, 800, "tetris");
    SetTargetFPS(60);

    piece_configs::t_piece piece1;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_RIGHT)) {
            piece1.rotation = ((piece1.rotation + 1) % 4);
        }
        if (IsKeyPressed(KEY_LEFT)) {
            piece1.rotation = ((piece1.rotation + 3) % 4);
        }
        BeginDrawing();
            ClearBackground(RAYWHITE);
            drawPiece(piece1.rotation, 5, 5, piece1);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

void drawPiece(int rotation, int gridX, int gridY, const piece_configs::t_piece& piece) {
    const auto shape = piece.positions[rotation];
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (shape[row][col] == 1) {
                DrawRectangle((col*30), (row*30), 30, 30, PURPLE);
            }
        }
    }
}
