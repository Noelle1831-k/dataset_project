#include "app.h"

void record_state(Arena *a) {
    Snapshot *s = NULL;
    int bytes = 0;
    if (a == NULL) {
        return;
    }
    if (a->hist_count >= HIST_LIMIT) {
        free(a->hist[0].players);
        memmove(&a->hist[0], &a->hist[1],
            sizeof(Snapshot) * (size_t)(HIST_LIMIT - 1));
        a->hist_count = HIST_LIMIT - 1;
    }
    s = &a->hist[a->hist_count];
    s->players = NULL;
    s->count = a->count;
    s->zw = a->zw;
    s->zh = a->zh;
    s->kills = a->kills;
    s->turns = a->turns;
    bytes = (int)(sizeof(Player) * (size_t)a->count);
    if (bytes > 0) {
        s->players = (Player *)malloc((size_t)bytes);
        if (s->players == NULL) {
            return;
        }
        memcpy(s->players, a->players, (size_t)bytes);
    }
    a->hist_count += 1;
    a->turns += 1;
}

int history_depth(const Arena *a) {
    if (a == NULL) {
        return 0;
    }
    return a->hist_count;
}

void do_undo(Arena *a, char tokens[][TOKEN_LEN], int ntok) {
    int k = 1;
    int actual = 0;
    int idx = 0;
    int i = 0;
    Snapshot *t = NULL;
    if (ntok > 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (a == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    if (ntok == 2) {
        if (!parse_int(tokens[1], &k)) {
            printf("ERR BAD_ARGS\n");
            return;
        }
    }
    if (k < 0) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    actual = k;
    if (actual > a->hist_count) {
        actual = a->hist_count;
    }
    if (actual > 0) {
        idx = a->hist_count - actual;
        t = &a->hist[idx];
        if (t->players != NULL && t->count > 0) {
            memcpy(a->players, t->players, sizeof(Player) * (size_t)t->count);
        }
        a->count = t->count;
        a->zw = t->zw;
        a->zh = t->zh;
        a->kills = t->kills;
        a->turns = t->turns;
        i = idx;
        while (i < a->hist_count) {
            free(a->hist[i].players);
            a->hist[i].players = NULL;
            i += 1;
        }
        a->hist_count = idx;
    }
    printf("OK UNDO %d\n", actual);
}
