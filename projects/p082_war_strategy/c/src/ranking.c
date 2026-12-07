#include "app.h"

typedef struct {
    int score;
    int tid;
} RankEntry;

int territory_score(const Territory *territory) {
    return territory->value * 2 + territory->garrison + territory->level * 15;
}

static bool rank_before(const RankEntry *left, const RankEntry *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    return left->tid < right->tid;
}

void rank_lines(const Game *game, int limit, char *out) {
    if (limit <= 0 || limit > 64) {
        error_line("BAD_K", out);
        return;
    }
    RankEntry scored[MAX_TERRITORIES];
    int count = game->n;
    for (int index = 0; index < count; index += 1) {
        scored[index].score = territory_score(&game->terr[index]);
        scored[index].tid = index + 1;
    }
    for (int left = 1; left < count; left += 1) {
        RankEntry key = scored[left];
        int hole = left - 1;
        while (hole >= 0 && rank_before(&key, &scored[hole])) {
            scored[hole + 1] = scored[hole];
            hole -= 1;
        }
        scored[hole + 1] = key;
    }
    int bound = limit;
    if (bound > count) {
        bound = count;
    }
    int used = 0;
    out[0] = '\0';
    for (int position = 0; position < bound; position += 1) {
        used += sprintf(out + used, "RANK %d %d %d\n", position + 1, scored[position].tid,
                        scored[position].score);
    }
    if (used > 0) {
        out[used - 1] = '\0';
    }
}
