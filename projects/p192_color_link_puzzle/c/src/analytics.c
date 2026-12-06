#include "app.h"

void command_stats(Game *game, char **tokens, int argc) {
    int filled = 0;
    int average = 0;
    int colors[10];
    int counts[10];
    int distinct = 0;
    int color = 0;
    int i = 0;
    int j = 0;
    (void)tokens;
    if (argc != 1) {
        print_error("ARGS");
        return;
    }
    if (!game->initialized) {
        print_error("NOSTATE");
        return;
    }
    filled = game_filled(game);
    average = game->moves > 0 ? game->score / game->moves : 0;
    for (color = 1; color <= 9; color += 1) {
        int amount = game_color_count(game, color);
        if (amount > 0) {
            colors[distinct] = color;
            counts[distinct] = amount;
            distinct += 1;
        }
    }
    for (i = 0; i < distinct; i += 1) {
        for (j = i + 1; j < distinct; j += 1) {
            if (counts[j] > counts[i] || (counts[j] == counts[i] && colors[j] < colors[i])) {
                int swap_count = counts[i];
                int swap_color = colors[i];
                counts[i] = counts[j];
                colors[i] = colors[j];
                counts[j] = swap_count;
                colors[j] = swap_color;
            }
        }
    }
    printf("STATS score=%d moves=%d adds=%d links=%d filled=%d empty=%d colors=%d avg_gain=%d\n",
        game->score, game->moves, game->adds, game->links, filled,
        game_empty(game), distinct, average);
    for (i = 0; i < distinct; i += 1) {
        int share = filled > 0 ? counts[i] * 10000 / filled : 0;
        printf("HIST %d %d %d\n", colors[i], counts[i], share);
    }
}
