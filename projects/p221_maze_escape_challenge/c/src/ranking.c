#include "app.h"

static int compare_runs(const void *left, const void *right) {
    const Run *a = (const Run *)left;
    const Run *b = (const Run *)right;
    if (a->ticks != b->ticks) {
        return a->ticks < b->ticks ? -1 : 1;
    }
    if (a->moves != b->moves) {
        return a->moves < b->moves ? -1 : 1;
    }
    if (a->level != b->level) {
        return a->level > b->level ? -1 : 1;
    }
    if (a->run_id != b->run_id) {
        return a->run_id < b->run_id ? -1 : 1;
    }
    return 0;
}

int rank_lines(Game *game, const char *token, char lines[][MAP_LINE_LEN], int capacity) {
    int wanted = 0;
    if (!parse_positive(token, MAX_RANK, &wanted)) {
        snprintf(lines[0], MAP_LINE_LEN, "ERR ARG");
        return 1;
    }
    if (game->run_count == 0) {
        snprintf(lines[0], MAP_LINE_LEN, "RANK EMPTY");
        return 1;
    }
    Run ordered[RUN_CAPACITY];
    int index = 0;
    while (index < game->run_count) {
        ordered[index] = game->runs[index];
        index += 1;
    }
    qsort(ordered, game->run_count, sizeof(Run), compare_runs);
    int shown = game->run_count;
    if (shown > wanted) {
        shown = wanted;
    }
    if (shown > capacity - 1) {
        shown = capacity - 1;
    }
    snprintf(lines[0], MAP_LINE_LEN, "RANK %d", shown);
    int position = 0;
    while (position < shown) {
        const Run *run = &ordered[position];
        snprintf(lines[position + 1], MAP_LINE_LEN,
                 "%d level=%d ticks=%d moves=%d run=%d",
                 position + 1, run->level, run->ticks, run->moves, run->run_id);
        position += 1;
    }
    return shown + 1;
}
