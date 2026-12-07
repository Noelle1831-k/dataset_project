#include "app.h"

void stats_text(const Game *game, char *out, size_t cap) {
    int total = game->valid_swaps + game->invalid_swaps;
    int average = 0;
    if (game->valid_swaps > 0) {
        average = game->score / game->valid_swaps;
    }
    int used = snprintf(out, cap,
        "STATS swaps=%d valid=%d invalid=%d cleared=%d maxcombo=%d "
        "avg=%d colors=",
        total, game->valid_swaps, game->invalid_swaps,
        game->total_cleared, game->max_combo, average);
    for (int color = 0; color < COLOR_COUNT; color += 1) {
        if (used < 0 || (size_t)used >= cap) {
            break;
        }
        int written = snprintf(out + used, cap - (size_t)used,
            color == 0 ? "%d:%d" : ",%d:%d",
            color, game->color_counts[color]);
        if (written < 0) {
            break;
        }
        used += written;
    }
}
