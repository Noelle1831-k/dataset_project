#include "app.h"

const char *bounds_error(const Game *game, int r, int c) {
    if (r < 0 || r >= game->rows || c < 0 || c >= game->cols) {
        return "ERR BOUNDS";
    }
    return NULL;
}

void cell_query(const Game *game, int r, int c, char *out, size_t cap) {
    const char *error = bounds_error(game, r, c);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    int color = get_cell(game, r, c);
    snprintf(out, cap, "CELL %d %d %d", r, c, color);
}

void state_query(const Game *game, char *out, size_t cap) {
    snprintf(out, cap,
        "STATE rows=%d cols=%d moves=%d level=%d score=%d cleared=%d "
        "target=%d maxcombo=%d status=%s",
        game->rows, game->cols, game->moves, game->level, game->score,
        game->total_cleared, game->target, game->max_combo,
        status_text(game));
}
