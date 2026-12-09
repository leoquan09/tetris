#include "raylib.h"
#include "pieceConfigs.h"
#include <array>
#include <vector>
#include <random>

constexpr int CELL_SIZE = 30;
constexpr int GRID_COLS = 10;
constexpr int GRID_ROWS = 20;
constexpr int SCREEN_WIDTH = GRID_COLS * CELL_SIZE;
constexpr int SCREEN_HEIGHT = GRID_ROWS * CELL_SIZE;

void drawPiece(const std::vector<piece_configs::Piece>& pieces);
void createPiece(std::vector<char>& bag, const std::vector<char>& types, std::vector<piece_configs::Piece>& placedPieces);
bool isValidPosition(const piece_configs::Piece& piece, int testX, int testY, int testRotation, const std::vector<std::vector<int>>& lock_grid);
void updateGrid(std::vector<std::vector<int>>& lock_grid, const std::vector<piece_configs::Piece>& pieces);
bool isLockedAboveTop(const piece_configs::Piece& piece);

int main() {
    std::vector<char> types = {'i', 'o', 't', 's', 'z', 'j', 'l'};
    std::vector<char> bag = {'i', 'o', 't', 's', 'z', 'j', 'l'};
    std::vector<piece_configs::Piece> placedPieces;
    std::vector<std::vector<int>> lock_grid(GRID_ROWS, std::vector<int>(GRID_COLS, 0));
    bool gameOver = false;

    createPiece(bag, types, placedPieces);

    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "tetris");
    SetTargetFPS(60);

    float timer = 0.0f;
    float interval = 0.5f;

    while (!WindowShouldClose()) {
        timer += GetFrameTime();

        if (!gameOver && !placedPieces.empty()) {
            auto& current = placedPieces.back();

            if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_W)) {
                int nextRot = (current.rotation + 1) % 4;
                if (isValidPosition(current, current.x, current.y, nextRot, lock_grid)) {
                    current.rotation = nextRot;
                }
            }

            if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_S)) {
                int nextRot = (current.rotation + 3) % 4;
                if (isValidPosition(current, current.x, current.y, nextRot, lock_grid)) {
                    current.rotation = nextRot;
                }
            }

            if (IsKeyPressed(KEY_A)) {
                if (isValidPosition(current, current.x - CELL_SIZE, current.y, current.rotation, lock_grid)) {
                    current.x -= CELL_SIZE;
                }
            }

            if (IsKeyPressed(KEY_D)) {
                if (isValidPosition(current, current.x + CELL_SIZE, current.y, current.rotation, lock_grid)) {
                    current.x += CELL_SIZE;
                }
            }

            if (IsKeyPressed(KEY_SPACE)) {
                while (isValidPosition(current, current.x, current.y + CELL_SIZE, current.rotation, lock_grid)) {
                    current.y += CELL_SIZE;
                }

                updateGrid(lock_grid, placedPieces);

                if (isLockedAboveTop(current)) {
                    gameOver = true;
                }

                createPiece(bag, types, placedPieces);

                auto& nextPiece = placedPieces.back();
                if (!isValidPosition(nextPiece, nextPiece.x, nextPiece.y, nextPiece.rotation, lock_grid)) {
                    gameOver = true;
                }
            }
        }

        if (!gameOver && timer >= interval) {
            timer -= interval;
            auto& current = placedPieces.back();

            if (isValidPosition(current, current.x, current.y + CELL_SIZE, current.rotation, lock_grid)) {
                current.y += CELL_SIZE;
            } else {
                updateGrid(lock_grid, placedPieces);
                createPiece(bag, types, placedPieces);

                auto& nextPiece = placedPieces.back();
                if (!isValidPosition(nextPiece, nextPiece.x, nextPiece.y, nextPiece.rotation, lock_grid)) {
                    gameOver = true;
                }
            }
        }

        BeginDrawing();
            ClearBackground(BLACK);
            drawPiece(placedPieces);
            if (gameOver) {
                ClearBackground(BLACK);
                DrawText("GAME OVER", 65, 270, 30, RED);
            }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

void drawPiece(const std::vector<piece_configs::Piece>& pieces) {
    for (const auto& piece : pieces) {
        const auto& shape = piece.positions[piece.rotation];
        int size = static_cast<int>(shape.size());

        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                if (shape[row][col] == 1) {
                    DrawRectangle(
                        piece.x + (col * CELL_SIZE),
                        piece.y + (row * CELL_SIZE),
                        CELL_SIZE,
                        CELL_SIZE,
                        piece.color
                    );
                }
            }
        }
    }
}

bool isLockedAboveTop(const piece_configs::Piece& piece) {
    const auto& shape = piece.positions[piece.rotation];
    int size = static_cast<int>(shape.size());
    int baseRow = piece.y / CELL_SIZE;

    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            if (shape[row][col] == 1 && (baseRow + row) < 0) {
                return true;
            }
        }
    }
    return false;
}

bool isValidPosition(const piece_configs::Piece& piece, int testX, int testY, int testRotation, const std::vector<std::vector<int>>& lock_grid) {
    const auto& shape = piece.positions[testRotation];
    int gridSize = static_cast<int>(shape.size());

    for (int row = 0; row < gridSize; ++row) {
        for (int col = 0; col < gridSize; ++col) {
            if (shape[row][col] == 1) {
                int blockX = testX + (col * CELL_SIZE);
                int blockY = testY + (row * CELL_SIZE);

                if (blockX < 0 || blockX >= SCREEN_WIDTH || blockY >= SCREEN_HEIGHT) {
                    return false;
                }

                int gridCol = blockX / CELL_SIZE;
                int gridRow = blockY / CELL_SIZE;
                if (gridRow >= 0 && gridRow < GRID_ROWS && gridCol >= 0 && gridCol < GRID_COLS) {
                    if (lock_grid[gridRow][gridCol] != 0) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

void updateGrid(std::vector<std::vector<int>>& lock_grid, const std::vector<piece_configs::Piece>& pieces) {
    int rows = static_cast<int>(lock_grid.size());
    int cols = rows > 0 ? static_cast<int>(lock_grid[0].size()) : 0;

    lock_grid.assign(rows, std::vector<int>(cols, 0));
    int lockedCount = static_cast<int>(pieces.size());
    for (int i = 0; i < lockedCount; ++i) {
        const auto& piece = pieces[i];
        const auto& shape = piece.positions[piece.rotation];
        int size = static_cast<int>(shape.size());
        int baseRow = piece.y / CELL_SIZE;
        int baseCol = piece.x / CELL_SIZE;

        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                if (shape[row][col] == 1) {
                    int r = baseRow + row;
                    int c = baseCol + col;
                    if (r >= 0 && r < rows && c >= 0 && c < cols) {
                        lock_grid[r][c] = 1;
                    }
                }
            }
        }
    }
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
