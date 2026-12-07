#include "app.hpp"

static const int STAR_POINTS = 10;
static const int BONUS_BASE = 100;
static const int BONUS_STEP = 2;

static bool moveBlocked(const Game &game, int nr, int nc) {
    if (nr < 0 || nc < 0 || nr >= game.rows || nc >= game.cols) {
        return true;
    }
    return game.cell(nr, nc) == WALL;
}

std::string cmdInit(Game &game, History &history, const Tokens &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    int rows = 0;
    int cols = 0;
    if (!parsePair(tokens, rows, cols)) {
        return "ERR ARGS";
    }
    if (rows < 1 || cols < 1 || rows > MAX_DIM || cols > MAX_DIM) {
        return "ERR RANGE";
    }
    game.inited = true;
    game.level = 1;
    game.score = 0;
    game.totTicks = 0;
    game.totMoves = 0;
    game.totBlocked = 0;
    game.totStars = 0;
    game.resetLevel(rows, cols);
    history.clear();
    return "INIT " + std::to_string(rows) + " " + std::to_string(cols) + " " +
           std::to_string(rows - 1) + " " + std::to_string(cols - 1);
}

std::string cmdSet(Game &game, const Tokens &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARGS";
    }
    int r = 0;
    int c = 0;
    if (!parseIntToken(tokens[0], r) || !parseIntToken(tokens[1], c)) {
        return "ERR ARGS";
    }
    int kind = parseCellType(tokens[2]);
    if (kind < 0) {
        return "ERR TYPE";
    }
    if (r < 0 || c < 0 || r >= game.rows || c >= game.cols) {
        return "ERR RANGE";
    }
    game.put(r, c, kind);
    return "OK " + std::to_string(r) + " " + std::to_string(c) + " " + std::to_string(kind);
}

std::string cmdMove(Game &game, History &history, const Tokens &tokens) {
    if (game.completed) {
        return "ERR STATE";
    }
    if (tokens.size() != 1) {
        return "ERR ARGS";
    }
    int dr = 0;
    int dc = 0;
    if (!parseDir(tokens[0], dr, dc)) {
        return "ERR DIR";
    }
    int nr = game.pr + dr;
    int nc = game.pc + dc;
    game.ticks += 1;
    game.totTicks += 1;
    if (moveBlocked(game, nr, nc)) {
        game.blocked += 1;
        game.totBlocked += 1;
        history.record(game);
        return "BLOCKED " + std::to_string(game.blocked);
    }
    int prior = game.cell(nr, nc);
    history.record(game, nr, nc, prior);
    game.pr = nr;
    game.pc = nc;
    game.moves += 1;
    game.totMoves += 1;
    if (prior == STAR) {
        game.score += STAR_POINTS;
        game.stars += 1;
        game.totStars += 1;
        game.put(nr, nc, OPEN);
    }
    if (prior == EXIT) {
        game.completed = true;
        int bonus = BONUS_BASE - BONUS_STEP * game.ticks;
        if (bonus < 0) {
            bonus = 0;
        }
        game.score += bonus;
        return "WIN " + std::to_string(nr) + " " + std::to_string(nc) + " " +
               std::to_string(game.score) + " " + std::to_string(game.ticks);
    }
    return "MOVE " + std::to_string(nr) + " " + std::to_string(nc) + " " +
           std::to_string(game.score);
}

std::string cmdNext(Game &game, History &history, const Tokens &tokens) {
    if (!tokens.empty()) {
        return "ERR ARGS";
    }
    if (!game.completed) {
        return "ERR STATE";
    }
    game.level += 1;
    int rows = game.rows + 1;
    int cols = game.cols + 1;
    if (rows > MAX_DIM) {
        rows = MAX_DIM;
    }
    if (cols > MAX_DIM) {
        cols = MAX_DIM;
    }
    game.resetLevel(rows, cols);
    history.clear();
    return "NEXT " + std::to_string(game.level) + " " + std::to_string(rows) + " " +
           std::to_string(cols);
}
