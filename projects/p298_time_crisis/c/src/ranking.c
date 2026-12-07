#include "app.h"

static int rank_cmp(const void *pa, const void *pb) {
    const Enemy *a = (const Enemy *)pa;
    const Enemy *b = (const Enemy *)pb;
    if (a->threat != b->threat) {
        return a->threat < b->threat ? 1 : -1;
    }
    if (a->hp != b->hp) {
        return a->hp < b->hp ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void cmd_rank(App *app, Tokens *args, char *out) {
    if (args->count != 1) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    int k = 0;
    if (!parse_range(args->tokens[0], 1, MAX_ENEMIES, &k)) {
        strcpy(out, "ERR ARG_RANGE");
        return;
    }
    Enemy live[MAX_ENEMIES];
    int live_count = 0;
    int pos = 0;
    while (pos < app->enemy_count) {
        if (app->enemies[pos].alive) {
            live[live_count] = app->enemies[pos];
            live_count += 1;
        }
        pos += 1;
    }
    qsort(live, (size_t)live_count, sizeof(Enemy), rank_cmp);
    int limit = k;
    if (limit > live_count) {
        limit = live_count;
    }
    snprintf(out, OUT_MAX, "OK RANK count=%d", limit);
    char line[160];
    pos = 0;
    while (pos < limit) {
        snprintf(line, sizeof(line), "\nR %d %s %s %d %d", pos + 1,
                 live[pos].id, live[pos].etype, live[pos].threat, live[pos].hp);
        strcat(out, line);
        pos += 1;
    }
}
