#include "app.h"

const char *status_name(int code) {
    if (code == 0) {
        return "READY";
    }
    if (code == 1) {
        return "WON";
    }
    if (code == 2) {
        return "GAMEOVER";
    }
    return "UNKNOWN";
}

void format_state_header(const Game *game, char *buffer, size_t capacity) {
    snprintf(buffer, capacity, "STATE %d %d %d %d %d %d %s",
             game->w, game->h, game->moves_left, game->score,
             game->cleared, game->target, status_name(game->status));
}

void format_row(const Game *game, int r, char *buffer, size_t capacity) {
    int length = snprintf(buffer, capacity, "ROW %d", r);
    for (int c = 0; c < game->w; c += 1) {
        if (length > 0 && (size_t)length < capacity) {
            length += snprintf(buffer + length, capacity - (size_t)length,
                               " %d", get_cell(game, r, c));
        }
    }
}

void format_stats_header(const Game *game, char *buffer, size_t capacity) {
    snprintf(buffer, capacity,
             "STATS cells=%d moves=%d score=%d cleared=%d combo=%d max_combo=%d target=%d status=%s",
             game->w * game->h, game->moves_left, game->score, game->cleared,
             game->combo, game->max_combo, game->target,
             status_name(game->status));
}

void format_colors_line(const Game *game, char *buffer, size_t capacity) {
    int counts[MAX_CELLS];
    int length;
    color_counts(game, counts);
    length = snprintf(buffer, capacity, "COLORS");
    for (int i = 0; i < game->colors; i += 1) {
        if (length > 0 && (size_t)length < capacity) {
            length += snprintf(buffer + length, capacity - (size_t)length,
                               " %d:%d", i, counts[i]);
        }
    }
}

void format_scan_line(const Candidate *candidates, int count, char *buffer, size_t capacity) {
    if (count <= 0) {
        snprintf(buffer, capacity, "SCAN 0 -1 -1 -1 -1 0");
        return;
    }
    Candidate best = best_swap(candidates, count);
    snprintf(buffer, capacity, "SCAN %d %d %d %d %d %d",
             count, best.r1, best.c1, best.r2, best.c2, best.matches);
}
