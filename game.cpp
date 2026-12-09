#include "raylib.h"
#include "pieceConfigs.h"
#include <array>
#include <vector>
#include <iostream>
#include <random>

constexpr int CELL_SIZE = 30;
constexpr int GRID_COLS = 10;
constexpr int GRID_ROWS = 20;
constexpr int SCREEN_WIDTH = GRID_COLS * CELL_SIZE;
constexpr int SCREEN_HEIGHT = GRID_ROWS * CELL_SIZE;

void drawGrid(const std::vector<std::vector<int>>& grid);
void drawActivePiece(const piece_configs::Piece& piece);
piece_configs::Piece createPiece(std::vector<char>& bag, const std::vector<char>& types);
bool isValidPosition(const piece_configs::Piece& piece, int testX, int testY, int testRotation, const std::vector<std::vector<int>>& lock_grid);
void stampPieceToGrid(std::vector<std::vector<int>>& lock_grid, const piece_configs::Piece& piece);
bool isLockedAboveTop(const piece_configs::Piece& piece);
void checkClears(std::vector<std::vector<int>>& grid);
void printGrid(const std::vector<std::vector<int>>& lock_grid);
void lockAndSpawnPiece(
    piece_configs::Piece& activePiece,
    std::vector<std::vector<int>>& lock_grid,
    std::vector<char>& bag,
    const std::vector<char>& types,
    bool& gameOver
);

int main() {
    const std::vector<char> types = {'i', 'o', 't', 's', 'z', 'j', 'l'};
    std::vector<char> bag = {'i', 'o', 't', 's', 'z', 'j', 'l'};
    std::vector<std::vector<int>> lock_grid(GRID_ROWS, std::vector<int>(GRID_COLS, 0));
    bool gameOver = false;

    piece_configs::Piece activePiece = createPiece(bag, types);
    if (!isValidPosition(activePiece, activePiece.x, activePiece.y, activePiece.rotation, lock_grid)) {
        gameOver = true;
    }

    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "tetris");
    SetTargetFPS(60);

    float timer = 0.0f;
    float interval = 0.5f;

    while (!WindowShouldClose()) {
        timer += GetFrameTime();

        if (!gameOver) {
            if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_W)) {
                int nextRot = (activePiece.rotation + 1) % 4;
                if (isValidPosition(activePiece, activePiece.x, activePiece.y, nextRot, lock_grid)) {
                    activePiece.rotation = nextRot;
                }
            }

            if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_S)) {
                int nextRot = (activePiece.rotation + 3) % 4;
                if (isValidPosition(activePiece, activePiece.x, activePiece.y, nextRot, lock_grid)) {
                    activePiece.rotation = nextRot;
                }
            }

            if (IsKeyPressed(KEY_A)) {
                if (isValidPosition(activePiece, activePiece.x - CELL_SIZE, activePiece.y, activePiece.rotation, lock_grid)) {
                    activePiece.x -= CELL_SIZE;
                }
            }

            if (IsKeyPressed(KEY_D)) {
                if (isValidPosition(activePiece, activePiece.x + CELL_SIZE, activePiece.y, activePiece.rotation, lock_grid)) {
                    activePiece.x += CELL_SIZE;
                }
            }

            if (IsKeyPressed(KEY_SPACE)) {
                while (isValidPosition(activePiece, activePiece.x, activePiece.y + CELL_SIZE, activePiece.rotation, lock_grid)) {
                    activePiece.y += CELL_SIZE;
                }
                lockAndSpawnPiece(activePiece, lock_grid, bag, types, gameOver);
                timer = 0.0f;
            }
        }

        if (!gameOver && timer >= interval) {
            timer -= interval;

            if (isValidPosition(activePiece, activePiece.x, activePiece.y + CELL_SIZE, activePiece.rotation, lock_grid)) {
                activePiece.y += CELL_SIZE;
            } else {
                lockAndSpawnPiece(activePiece, lock_grid, bag, types, gameOver);
            }
        }

        BeginDrawing();
            ClearBackground(BLACK);
            drawGrid(lock_grid);
            if (!gameOver) {
                drawActivePiece(activePiece);
            }
            if (gameOver) {
                DrawText("GAME OVER", 65, 270, 30, RED);
            }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

void lockAndSpawnPiece(
    piece_configs::Piece& activePiece,
    std::vector<std::vector<int>>& lock_grid,
    std::vector<char>& bag,
    const std::vector<char>& types,
    bool& gameOver
) {
    stampPieceToGrid(lock_grid, activePiece);

    if (isLockedAboveTop(activePiece)) {
        printGrid(lock_grid);
        gameOver = true;
        return;
    }

    checkClears(lock_grid);
    printGrid(lock_grid);

    activePiece = createPiece(bag, types);
    if (!isValidPosition(activePiece, activePiece.x, activePiece.y, activePiece.rotation, lock_grid)) {
        gameOver = true;
    }
}

void drawGrid(const std::vector<std::vector<int>>& grid) {
    int rows = static_cast<int>(grid.size());
    for (int row = 0; row < rows; ++row) {
        int cols = static_cast<int>(grid[row].size());
        for (int col = 0; col < cols; ++col) {
            if (grid[row][col] != 0) {
                DrawRectangle(
                    col * CELL_SIZE,
                    row * CELL_SIZE,
                    CELL_SIZE,
                    CELL_SIZE,
                    GRAY
                );
            }
        }
    }
}

void drawActivePiece(const piece_configs::Piece& piece) {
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

void checkClears(std::vector<std::vector<int>>& grid) {
    if (grid.empty()) return;
    int cols = static_cast<int>(grid[0].size());
    std::vector<int> emptyRow(cols, 0);
    std::vector<int> clearableRows;

    for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
        bool full = true;
        for (int col = 0; col < cols; ++col) {
            if (grid[row][col] == 0) {
                full = false;
                break;
            }
        }
        if (full) {
            clearableRows.push_back(row);
        }
    }

    for (int i = static_cast<int>(clearableRows.size()) - 1; i >= 0; --i) {
        grid.erase(grid.begin() + clearableRows[i]);
        grid.insert(grid.begin(), emptyRow);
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

void stampPieceToGrid(std::vector<std::vector<int>>& lock_grid, const piece_configs::Piece& piece) {
    int rows = static_cast<int>(lock_grid.size());
    int cols = rows > 0 ? static_cast<int>(lock_grid[0].size()) : 0;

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

void printGrid(const std::vector<std::vector<int>>& lock_grid) {
    int rows = static_cast<int>(lock_grid.size());
    int cols = rows > 0 ? static_cast<int>(lock_grid[0].size()) : 0;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            std::cout << lock_grid[r][c] << ' ';
        }
        std::cout << '\n';
    }
    std::cout << "-------------------" << std::endl;
}

piece_configs::Piece createPiece(std::vector<char>& bag, const std::vector<char>& types) {
    if (bag.empty()) {
        bag = types;
    }

    static thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<std::size_t> dist(0, bag.size() - 1);
    std::size_t randomIndex = dist(gen);

    char randomType = bag[randomIndex];
    bag.erase(bag.begin() + randomIndex);

    return piece_configs::Piece{randomType};
}
