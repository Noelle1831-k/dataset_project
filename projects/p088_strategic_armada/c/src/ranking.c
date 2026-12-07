#include "app.h"

long long score_of(const Ship *ship) {
    return ship->power * 10 + ship->hull * 3 + (long long)ship->upgrades * 7;
}

int rank_compare(const void *left, const void *right) {
    const Ship *a = (const Ship *)left;
    const Ship *b = (const Ship *)right;
    long long score_a = score_of(a);
    long long score_b = score_of(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

int rank_ships(Armada *state, Ship *out) {
    int count = ordered_ships(state, out);
    qsort(out, (size_t)count, sizeof(Ship), rank_compare);
    return count;
}

void cmd_rank(Armada *state, Args *args) {
    if (args->argc > 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long limit = DEFAULT_TOP;
    if (args->argc == 1) {
        if (!parse_int_token(args->argv[0], &limit)) {
            printf("ERR ARGS\n");
            return;
        }
        if (limit <= 0) {
            printf("ERR RANGE\n");
            return;
        }
    }
    if (limit > MAX_TOP) {
        limit = MAX_TOP;
    }
    Ship ranked[MAX_SHIPS];
    int count = rank_ships(state, ranked);
    if ((long long)count < limit) {
        limit = count;
    }
    printf("OK RANK n=%lld\n", limit);
    for (long long index = 0; index < limit; index += 1) {
        const Ship *ship = &ranked[index];
        printf("R %lld %s %lld\n", index + 1, ship->sid, score_of(ship));
    }
}
