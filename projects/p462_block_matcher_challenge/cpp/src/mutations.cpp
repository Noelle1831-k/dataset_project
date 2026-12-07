#include "app.hpp"

using namespace std;

bool adjacent(int r1, int c1, int r2, int c2) {
    int distance = abs(r1 - r2) + abs(c1 - c2);
    return distance == 1;
}

int detectMatches(const Game &game, vector<vector<bool>> &marks) {
    marks.assign(game.rows, vector<bool>(game.cols, false));
    for (int r = 0; r < game.rows; r += 1) {
        int c = 0;
        while (c < game.cols) {
            int start = c;
            int color = getCell(game, r, c);
            while (c + 1 < game.cols && getCell(game, r, c + 1) == color) {
                c += 1;
            }
            if (c - start + 1 >= 3) {
                for (int k = start; k <= c; k += 1) {
                    marks[r][k] = true;
                }
            }
            c += 1;
        }
    }
    for (int c = 0; c < game.cols; c += 1) {
        int r = 0;
        while (r < game.rows) {
            int start = r;
            int color = getCell(game, r, c);
            while (r + 1 < game.rows && getCell(game, r + 1, c) == color) {
                r += 1;
            }
            if (r - start + 1 >= 3) {
                for (int k = start; k <= r; k += 1) {
                    marks[k][c] = true;
                }
            }
            r += 1;
        }
    }
    int count = 0;
    for (int r = 0; r < game.rows; r += 1) {
        for (int c = 0; c < game.cols; c += 1) {
            if (marks[r][c]) {
                count += 1;
            }
        }
    }
    return count;
}

int removeMarked(Game &game, const vector<vector<bool>> &marks, int count) {
    for (int r = 0; r < game.rows; r += 1) {
        for (int c = 0; c < game.cols; c += 1) {
            if (marks[r][c]) {
                int color = getCell(game, r, c);
                game.colorCounts[color] += 1;
                game.totalCleared += 1;
                setCell(game, r, c, -1);
            }
        }
    }
    return count;
}

void collapseAndFill(Game &game) {
    for (int c = 0; c < game.cols; c += 1) {
        int writeRow = game.rows - 1;
        for (int readRow = game.rows - 1; readRow >= 0; readRow -= 1) {
            int color = getCell(game, readRow, c);
            if (color >= 0) {
                if (writeRow != readRow) {
                    setCell(game, writeRow, c, color);
                    setCell(game, readRow, c, -1);
                }
                writeRow -= 1;
            }
        }
        for (int r = writeRow; r >= 0; r -= 1) {
            game.fillId += 1;
            int color = (game.seed + 7 * game.fillId + 3 * r +
                5 * c + 2 * game.level) % COLOR_COUNT;
            setCell(game, r, c, color);
        }
    }
}

ResolveResult resolve(Game &game, int moveNo) {
    ResolveResult result;
    result.gain = 0;
    result.removed = 0;
    result.combo = 0;
    vector<vector<bool>> marks;
    while (result.combo < MAX_CASCADES) {
        int count = detectMatches(game, marks);
        if (count == 0) {
            break;
        }
        result.combo += 1;
        int removed = removeMarked(game, marks, count);
        int gain = removed * 10 * result.combo;
        game.score += gain;
        if (result.combo > game.maxCombo) {
            game.maxCombo = result.combo;
        }
        result.gain += gain;
        result.removed += removed;
        recordCascade(game, moveNo, result.combo, removed, gain);
        collapseAndFill(game);
    }
    return result;
}

SwapResult applySwap(Game &game, int r1, int c1, int r2, int c2) {
    SwapResult result;
    result.ok = false;
    result.code = "ERR GAME_OVER";
    if (!isActive(game)) {
        return result;
    }
    if (!inBounds(game, r1, c1) || !inBounds(game, r2, c2)) {
        result.code = "ERR BOUNDS";
        return result;
    }
    if (!adjacent(r1, c1, r2, c2)) {
        result.code = "ERR NOT_ADJACENT";
        return result;
    }
    pushSnapshot(game);
    int first = getCell(game, r1, c1);
    int second = getCell(game, r2, c2);
    setCell(game, r1, c1, second);
    setCell(game, r2, c2, first);
    vector<vector<bool>> marks;
    int count = detectMatches(game, marks);
    if (count == 0) {
        setCell(game, r1, c1, first);
        setCell(game, r2, c2, second);
        discardLast(game);
        game.invalidSwaps += 1;
        result.code = "ERR NO_MATCH";
        return result;
    }
    game.moves -= 1;
    game.validSwaps += 1;
    ResolveResult resolved = resolve(game, game.validSwaps);
    if (game.score >= game.target) {
        game.status = "WON";
    } else if (game.moves <= 0) {
        game.status = "LOST";
    }
    result.code = "OK";
    result.ok = true;
    result.data.gain = resolved.gain;
    result.data.score = game.score;
    result.data.moves = game.moves;
    result.data.combo = resolved.combo;
    result.data.cleared = resolved.removed;
    return result;
}
