/* Integer aggregate statistics and report formatting. */

#include "app.h"

static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

int hit_rate_bp(int hits, int shots) {
    if (shots <= 0) {
        return 0;
    }
    return (hits * 10000) / shots;
}

int median_score(const int *scores, int count) {
    if (count <= 0) {
        return 0;
    }
    int copy[MAX_TARGET_STORE];
    int i = 0;
    while (i < count) {
        copy[i] = scores[i];
        i += 1;
    }
    qsort(copy, (size_t)count, sizeof(int), cmp_int);
    int mid = count / 2;
    if (count % 2 == 1) {
        return copy[mid];
    }
    return (copy[mid - 1] + copy[mid]) / 2;
}

int best_target(const Game *game) {
    const Target *best = NULL;
    int i = 0;
    while (i < game->target_count) {
        const Target *target = &game->targets[i];
        if (best == NULL) {
            best = target;
        } else if (target->score > best->score) {
            best = target;
        } else if (target->score == best->score && target->id < best->id) {
            best = target;
        }
        i += 1;
    }
    if (best == NULL) {
        return 0;
    }
    return best->id;
}

void build_stats(const Game *game, Lines *out) {
    int total = game->target_count;
    int scores[MAX_TARGET_STORE];
    int total_score = 0;
    int i = 0;
    while (i < total) {
        scores[i] = game->targets[i].score;
        total_score += scores[i];
        i += 1;
    }
    int avg = 0;
    if (total > 0) {
        avg = total_score / total;
    }
    int xp = game->base_xp + game->score / 10;
    lines_add(out, "TARGETS %d", total);
    lines_add(out, "ACTIVE %d", alive_count(game));
    lines_add(out, "KILLED %d", killed_count(game));
    lines_add(out, "SHOTS %d", game->shots);
    lines_add(out, "HITS %d", game->hits);
    lines_add(out, "HITRATE %d", hit_rate_bp(game->hits, game->shots));
    lines_add(out, "SCORE %d", game->score);
    lines_add(out, "AVG %d", avg);
    lines_add(out, "MEDIAN %d", median_score(scores, total));
    lines_add(out, "BEST %d", best_target(game));
    lines_add(out, "XP %d", xp);
}

void cmd_stats(Game *game, const Toks *toks, Lines *out) {
    if (!game->ready) {
        lines_err(out, "NO_INIT");
        return;
    }
    if (toks->count != 1) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    build_stats(game, out);
}
