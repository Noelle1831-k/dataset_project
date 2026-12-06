#include "app.h"

static int rank_cmp(const void *va, const void *vb) {
    const Player *x = (const Player *)va;
    const Player *y = (const Player *)vb;
    if (x->kills != y->kills) {
        return x->kills > y->kills ? -1 : 1;
    }
    if (x->hp != y->hp) {
        return x->hp > y->hp ? -1 : 1;
    }
    if (x->weapon != y->weapon) {
        return x->weapon > y->weapon ? -1 : 1;
    }
    return strcmp(x->id, y->id);
}

void do_rank(Arena *a, char tokens[][TOKEN_LEN], int ntok) {
    Player buf[MAX_PLAYERS];
    int n = 0;
    int limit = 10;
    int i = 0;
    if (ntok > 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (ntok == 2) {
        if (!parse_int(tokens[1], &limit)) {
            printf("ERR BAD_ARGS\n");
            return;
        }
    }
    if (limit < 0) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (a == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    n = collect_alive(a, buf, MAX_PLAYERS);
    qsort(buf, (size_t)n, sizeof(Player), rank_cmp);
    if (limit > n) {
        limit = n;
    }
    while (i < limit) {
        const Player *p = &buf[i];
        printf("RANK %d %s %d %d %d %s\n", i + 1, p->id, p->kills, p->hp,
            p->weapon, p->squad);
        i += 1;
    }
    printf("OK RANK %d\n", limit);
}
