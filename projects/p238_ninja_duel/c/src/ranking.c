#include "app.h"

int ranking_score(const Ninja *n) {
    int total = n->hp * 100 + n->stamina * 10 + n->atk * 5;
    total += STANCE_SCORE[n->stance];
    return total;
}

static int comes_before(const Ninja *a, const Ninja *b) {
    int sa = ranking_score(a);
    int sb = ranking_score(b);
    if (sa > sb) {
        return 1;
    }
    if (sa < sb) {
        return 0;
    }
    return a->seq < b->seq;
}

void ranking_top(Store *s, char args[][TOKEN_MAX], int nargs, char *out) {
    Ninja *pool[MAX_NINJAS];
    long long k = 0;
    int duel = 0;
    int count = 0;
    int limit = 0;
    int off = 0;
    if (nargs != 2) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (!parse_duel(args[0], s->duels, &duel)) {
        strcpy(out, "ERR NO_DUEL");
        return;
    }
    if (!parse_int(args[1], &k)) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (k <= 0) {
        strcpy(out, "ERR ARGS");
        return;
    }
    count = query_living(s, duel, pool);
    for (int i = 1; i < count; i++) {
        Ninja *cur = pool[i];
        int j = i - 1;
        while (j >= 0 && comes_before(cur, pool[j])) {
            pool[j + 1] = pool[j];
            j -= 1;
        }
        pool[j + 1] = cur;
    }
    limit = count;
    if (k < count) {
        limit = (int)k;
    }
    off = snprintf(out, OUT_MAX, "TOP d%d %d", duel, limit);
    for (int i = 0; i < limit; i++) {
        off += snprintf(out + off, OUT_MAX - off, " %s:%d",
                        pool[i]->id, ranking_score(pool[i]));
    }
}
