#include "app.h"

#define MAX_NEAREST 200

int compare_hits(const void *left, const void *right) {
    const StarHit *a = (const StarHit *)left;
    const StarHit *b = (const StarHit *)right;
    if (a->dist != b->dist) {
        return a->dist - b->dist;
    }
    if (a->r != b->r) {
        return a->r - b->r;
    }
    return a->c - b->c;
}

void cmd_nearest(const Game *game, const Tokens *tokens, char *out) {
    out_clear(out);
    if (tokens->count != 1) {
        out_append(out, "ERR ARGS");
        return;
    }
    int limit = 0;
    if (!parse_int_token(tokens->items[0], &limit)) {
        out_append(out, "ERR ARGS");
        return;
    }
    if (limit < 1 || limit > MAX_NEAREST) {
        out_append(out, "ERR RANGE");
        return;
    }
    int capacity = game->rows * game->cols;
    StarHit *hits = (StarHit *)malloc(sizeof(StarHit) * (size_t)capacity);
    if (hits == NULL) {
        out_append(out, "ERR STATE");
        return;
    }
    int found = reachable_stars(game, hits, capacity);
    qsort(hits, (size_t)found, sizeof(StarHit), compare_hits);
    int shown = found;
    if (shown > limit) {
        shown = limit;
    }
    out_append(out, "NEAREST ");
    out_append_int(out, shown);
    for (int i = 0; i < shown; i += 1) {
        out_append(out, " ");
        out_append_int(out, hits[i].dist);
        out_append(out, " ");
        out_append_int(out, hits[i].r);
        out_append(out, " ");
        out_append_int(out, hits[i].c);
    }
    free(hits);
}
