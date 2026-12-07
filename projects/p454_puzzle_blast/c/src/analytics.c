#include "app.h"

int color_counts(const Game *game, int counts[6]) {
    for (int color = 0; color < 6; ++color) {
        counts[color] = 0;
    }
    for (int row = 0; row < game->n; ++row) {
        for (int col = 0; col < game->n; ++col) {
            int value = game->board[row][col];
            if (value >= 0 && value < game->colors) {
                counts[value] += 1;
            }
        }
    }
    return game->colors;
}

int mean_color(const Game *game, const int counts[6], int total) {
    if (total == 0) {
        return 0;
    }
    int weighted = 0;
    for (int color = 0; color < game->colors; ++color) {
        weighted += color * counts[color];
    }
    return weighted / total;
}

int report_stats(const Game *game, char lines[][TEXT_MAX], int max_lines) {
    int counts[6];
    color_counts(game, counts);
    int total = game->n * game->n;
    int mean = mean_color(game, counts, total);
    int produced = 0;
    if (produced < max_lines) {
        snprintf(lines[produced], TEXT_MAX,
                 "STATS score=%d cleared=%d moves_used=%d total=%d mean=%d",
                 game->score, game->cleared, game->moves_used, total, mean);
        produced += 1;
    }
    for (int color = 0; color < game->colors && produced < max_lines; ++color) {
        snprintf(lines[produced], TEXT_MAX, "C %d %d", color, counts[color]);
        produced += 1;
    }
    return produced;
}
