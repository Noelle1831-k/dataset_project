#include "app.hpp"

using namespace std;

int compute_score(const Board &board) {
    int givens = board.givens_count;
    int filled = filled_count(board);
    int score = (CELLS - givens) * 3;
    score += (filled - givens) * 7;
    score += board.hints * 4;
    score -= board.invalid * 2;
    score -= board.undos;
    return score;
}

string stats_line(const Board &board) {
    int givens = board.givens_count;
    int filled = filled_count(board);
    int empties = CELLS - filled;
    int conflicts = count_conflicts(board.cells);
    int candidates = candidate_total(board);
    int score = compute_score(board);
    return "STATS givens=" + to_string(givens) +
           " filled=" + to_string(filled) +
           " empties=" + to_string(empties) +
           " moves=" + to_string(board.moves) +
           " invalid=" + to_string(board.invalid) +
           " hints=" + to_string(board.hints) +
           " undos=" + to_string(board.undos) +
           " conflicts=" + to_string(conflicts) +
           " candidates=" + to_string(candidates) +
           " score=" + to_string(score);
}
