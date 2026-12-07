#include "app.h"

int progress_percent(const Board *board) {
    if (board->placed <= 0) {
        return 0;
    }
    int raw = (board->collected * 100) / board->placed;
    return clamp_int(raw, 0, 100);
}

int average_cost(const Board *board) {
    int cells = cell_count(board);
    if (cells <= 0) {
        return 0;
    }
    return total_cost(board) / cells;
}

const char *status_of(const Board *board) {
    if (mission_complete(board)) {
        return "COMPLETE";
    }
    return "ACTIVE";
}

void stats_line(const Board *board, char *out, size_t cap) {
    int visited = visited_count(board);
    int average = average_cost(board);
    int peak = max_cost(board);
    int progress = progress_percent(board);
    const char *status = status_of(board);
    snprintf(out, cap,
             "OK STATS turn=%d energy=%d score=%d placed=%d collected=%d "
             "visited=%d avgcost=%d maxcost=%d progress=%d status=%s undos=%d",
             board->turn, board->energy, board->score, board->placed,
             board->collected, visited, average, peak, progress, status,
             board->undos);
}
