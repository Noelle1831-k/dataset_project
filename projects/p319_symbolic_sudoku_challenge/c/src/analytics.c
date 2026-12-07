#include "app.h"

int compute_score(const Board *board) {
    int givens = board->givens_count;
    int filled = filled_count(board);
    int score = (CELLS - givens) * 3;
    score += (filled - givens) * 7;
    score += board->hints * 4;
    score -= board->invalid * 2;
    score -= board->undos;
    return score;
}

void stats_line(const Board *board, char *buf, size_t cap) {
    int givens = board->givens_count;
    int filled = filled_count(board);
    int empties = CELLS - filled;
    int conflicts = count_conflicts(board->cells);
    int candidates = candidate_total(board);
    int score = compute_score(board);
    snprintf(buf, cap,
             "STATS givens=%d filled=%d empties=%d moves=%d invalid=%d "
             "hints=%d undos=%d conflicts=%d candidates=%d score=%d",
             givens, filled, empties, board->moves, board->invalid,
             board->hints, board->undos, conflicts, candidates, score);
}
