#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Level *la = *(const Level **)left;
    const Level *lb = *(const Level **)right;
    if (la->score != lb->score) {
        return la->score > lb->score ? -1 : 1;
    }
    return strcmp(la->id, lb->id);
}

long long best_score(Store *st) {
    long long best = 0;
    int i;
    for (i = 0; i < st->count; i += 1) {
        if (st->levels[i].solved && st->levels[i].score > best) {
            best = st->levels[i].score;
        }
    }
    return best;
}

void cmd_top(Store *st, char **toks, int ntok) {
    Level *solved[MAX_LEVELS];
    long long k = 0;
    int total;
    int limit;
    int i;
    if (ntok != 2) {
        print_err("SYNTAX");
        return;
    }
    if (!parse_int(toks[1], &k)) {
        print_err("SYNTAX");
        return;
    }
    if (k < 1 || k > MAX_TOP) {
        print_err("BAD_K");
        return;
    }
    total = store_solved(st, solved, MAX_LEVELS);
    if (total == 0) {
        printf("TOP 0\n");
        return;
    }
    qsort(solved, (size_t)total, sizeof(Level *), compare_rank);
    limit = (int)k;
    if (limit > total) {
        limit = total;
    }
    printf("TOP %d\n", limit);
    for (i = 0; i < limit; i += 1) {
        printf("RANK %d %s %lld %d\n", i + 1, solved[i]->id, solved[i]->score,
               solved[i]->attempts);
    }
}
