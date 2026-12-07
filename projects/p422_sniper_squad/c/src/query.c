/* Filtering, range scans and per-target inspection. */

#include "app.h"

static int cmp_near(const void *left, const void *right) {
    const Target *a = *(const Target *const *)left;
    const Target *b = *(const Target *const *)right;
    if (a->dist != b->dist) {
        return a->dist < b->dist ? -1 : 1;
    }
    if (a->id == b->id) {
        return 0;
    }
    return a->id < b->id ? -1 : 1;
}

void cmd_query(Game *game, const Toks *toks, Lines *out) {
    if (!game->ready) {
        lines_err(out, "NO_INIT");
        return;
    }
    if (toks->count != 3) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    int lo = 0;
    int hi = 0;
    if (!parse_int(toks->items[1], &lo) || !parse_int(toks->items[2], &hi)) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    if (!in_range(lo, 0, 10000) || !in_range(hi, 0, 10000)) {
        lines_err(out, "RANGE");
        return;
    }
    if (lo > hi) {
        lines_err(out, "RANGE");
        return;
    }
    Target *rows[MAX_TARGET_STORE];
    int count = 0;
    int i = 0;
    while (i < game->target_count) {
        if (game->targets[i].dist >= lo && game->targets[i].dist <= hi) {
            rows[count] = &game->targets[i];
            count += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(Target *), cmp_near);
    lines_add(out, "COUNT %d", count);
    i = 0;
    while (i < count) {
        Target *target = rows[i];
        lines_add(out, "%d %s %d %d %d %d", target->id, target->name, target->dist,
                  target->priority, target->hp, target->score);
        i += 1;
    }
}

void cmd_status(Game *game, const Toks *toks, Lines *out) {
    if (!game->ready) {
        lines_err(out, "NO_INIT");
        return;
    }
    if (toks->count != 2) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    int id = 0;
    if (!parse_int(toks->items[1], &id) || !in_range(id, 1, MAX_TARGETS)) {
        lines_err(out, "BAD_ID");
        return;
    }
    Target *target = find_target(game, id);
    if (target == NULL) {
        lines_err(out, "NO_TARGET");
        return;
    }
    const char *state = "ACTIVE";
    if (target->hp <= 0) {
        state = "KILLED";
    }
    lines_add(out, "%d %s %d %d %d %d %d %d %s", target->id, target->name, target->dist,
              target->priority, target->hp, target->shots, target->hits, target->score, state);
}
