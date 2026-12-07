#include "common.h"

StatusCode dom_make(const char *id, int difficulty, int64_t pieces, Board *out) {
    if (difficulty < 1 || difficulty > 5 || pieces < 4 || pieces > 1000) { return ST_RANGE; }
    memset(out, 0, sizeof(*out));
    memcpy(out->id, id, strlen(id) + 1);
    out->difficulty = difficulty;
    out->pieces = pieces;
    return ST_OK;
}

int dom_is_complete(const Board *board) {
    return board->placed >= board->pieces;
}

const char *dom_status(const Board *board) {
    if (dom_is_complete(board)) {
        return "complete";
    }
    return "active";
}

int64_t dom_score(const Board *board) {
    int64_t base;
    int64_t penalty;
    if (!dom_is_complete(board)) {
        return 0;
    }
    base = board->pieces * 100 + board->difficulty * 50;
    penalty = board->elapsed * 2 + board->moves * 3 + board->hints * 25;
    if (base < penalty) {
        return 0;
    }
    return base - penalty;
}

int64_t dom_progress(const Board *board) {
    if (board->pieces <= 0) {
        return 0;
    }
    return (board->placed * 10000) / board->pieces;
}
