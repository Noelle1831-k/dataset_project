#include "app.hpp"

using namespace std;

Game createGame(int rows, int cols, int moves, int level, int seed) {
    Game game;
    game.rows = rows;
    game.cols = cols;
    game.moves = moves;
    game.level = level;
    game.seed = seed;
    game.target = 200 + level * 100;
    game.board.assign(rows, vector<int>(cols, 0));
    game.score = 0;
    game.totalCleared = 0;
    game.maxCombo = 0;
    game.status = "ACTIVE";
    game.validSwaps = 0;
    game.invalidSwaps = 0;
    game.colorCounts.assign(COLOR_COUNT, 0);
    game.fillId = 0;
    int state = (seed * 131 + level * 17 + 24601) % 32768;
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            state = (state * 1103 + 12345) % 32768;
            int color = state % COLOR_COUNT;
            int attempts = 0;
            while (attempts < 5) {
                bool horizontal = c >= 2 && game.board[r][c - 1] == color &&
                    game.board[r][c - 2] == color;
                bool vertical = r >= 2 && game.board[r - 1][c] == color &&
                    game.board[r - 2][c] == color;
                if (!horizontal && !vertical) {
                    break;
                }
                color = (color + 1) % COLOR_COUNT;
                attempts += 1;
            }
            game.board[r][c] = color;
        }
    }
    return game;
}

bool inBounds(const Game &game, int r, int c) {
    return r >= 0 && r < game.rows && c >= 0 && c < game.cols;
}

int getCell(const Game &game, int r, int c) {
    return game.board[r][c];
}

void setCell(Game &game, int r, int c, int color) {
    game.board[r][c] = color;
}

bool isActive(const Game &game) {
    return game.status == "ACTIVE";
}

string statusText(const Game &game) {
    if (game.status == "WON") {
        return "WON";
    }
    if (game.status == "LOST") {
        return "LOST";
    }
    return "ACTIVE";
}
