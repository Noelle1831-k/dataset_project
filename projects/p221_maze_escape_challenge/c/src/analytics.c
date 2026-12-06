#include "app.h"

void stats_line(const Game *game, char *output, size_t size) {
    long long total_ticks = 0;
    long long total_moves = 0;
    int best_ticks = 0;
    int worst_ticks = 0;
    int seen_levels = 0;
    int index = 0;
    while (index < game->run_count) {
        const Run *run = &game->runs[index];
        seen_levels |= 1 << run->level;
        total_ticks += run->ticks;
        total_moves += run->moves;
        if (best_ticks == 0 || run->ticks < best_ticks) {
            best_ticks = run->ticks;
        }
        if (run->ticks > worst_ticks) {
            worst_ticks = run->ticks;
        }
        index += 1;
    }
    int distinct = 0;
    int level = 1;
    while (level <= LEVEL_COUNT) {
        if ((seen_levels & (1 << level)) != 0) {
            distinct += 1;
        }
        level += 1;
    }
    long long average = 0;
    if (game->run_count > 0) {
        average = total_ticks / game->run_count;
    }
    snprintf(output, size,
             "STATS runs=%d completed_levels=%d total_ticks=%lld total_moves=%lld "
             "avg_ticks=%lld best_ticks=%d worst_ticks=%d",
             game->run_count, distinct, total_ticks, total_moves,
             average, best_ticks, worst_ticks);
}
