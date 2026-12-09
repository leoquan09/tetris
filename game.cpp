#include "raylib.h"
#include "pieceConfigs.h"
#include <array>
#include <vector>
#include <random>

void drawPiece(const std::vector<piece_configs::Piece>& pieces);
void createPiece(std::vector<char>& bag, const std::vector<char>& types, std::vector<piece_configs::Piece>& placedPieces);
bool isValidPosition(const piece_configs::Piece& piece, int testX, int testY, int testRotation);

int main() {
    std::vector<char> types = {'i', 'o', 't', 's', 'z', 'j', 'l'};
    std::vector<char> bag = {'i', 'o', 't', 's', 'z', 'j', 'l'};
    std::vector<piece_configs::Piece> placedPieces;
    bool needsNewPiece = true;

    // First piece creation
    createPiece(bag, types, placedPieces);

    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(300, 600, "tetris");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (needsNewPiece && placedPieces.back().y == 30) {
            createPiece(bag, types, placedPieces);
        }

        auto& current = placedPieces.back();

        if (IsKeyPressed(KEY_E)) {
            int nextRot = (current.rotation + 1) % 4;
            if (isValidPosition(current, current.x, current.y, nextRot)) {
                current.rotation = nextRot;
            }
        }

        if (IsKeyPressed(KEY_Q)) {
            int nextRot = (current.rotation + 3) % 4;
            if (isValidPosition(current, current.x, current.y, nextRot)) {
                current.rotation = nextRot;
            }
        }

        if (IsKeyPressed(KEY_A)) {
            if (isValidPosition(current, current.x - 30, current.y, current.rotation)) {
                current.x -= 30;
            }
        }

        if (IsKeyPressed(KEY_D)) {
            if (isValidPosition(current, current.x + 30, current.y, current.rotation)) {
                current.x += 30;
            }
        }


        BeginDrawing();
            ClearBackground(BLACK);
            drawPiece(placedPieces);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

void drawPiece(const std::vector<piece_configs::Piece>& pieces) {
    for (const auto& piece : pieces) {
        const auto& shape = piece.positions[piece.rotation];
        int gridSize = static_cast<int>(shape.size());

        for (int row = 0; row < gridSize; ++row) {
            for (int col = 0; col < gridSize; ++col) {
                if (shape[row][col] == 1) {
                    DrawRectangle(piece.x + (col * 30), piece.y + (row * 30), 30, 30, piece.color);
                }
            }
        }
    }
}

bool isValidPosition(const piece_configs::Piece& piece, int testX, int testY, int testRotation) {
    const auto& shape = piece.positions[testRotation];
    int gridSize = static_cast<int>(shape.size());

    for (int row = 0; row < gridSize; ++row) {
        for (int col = 0; col < gridSize; ++col) {
            if (shape[row][col] == 1) {
                int blockX = testX + (col * 30);
                int blockY = testY + (row * 30);
                if (blockX < 0 || blockX >= 300 || blockY >= 600) {
                    return false;
                }
            }
        }
    }
    return true;
}

void createPiece(std::vector<char>& bag, const std::vector<char>& types, std::vector<piece_configs::Piece>& placedPieces) {
    if (bag.empty()) {
        bag = types;
    }

    static thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<std::size_t> dist(0, bag.size() - 1);
    std::size_t randomIndex = dist(gen);

    char randomType = bag[randomIndex];
    bag.erase(bag.begin() + randomIndex);

    piece_configs::Piece newPiece{randomType};
    placedPieces.push_back(newPiece);
}
