#include "app.h"

typedef struct {
    long long score;
    int rid;
} ScoreRow;

static int compare_scores(const void *left, const void *right) {
    const ScoreRow *a = (const ScoreRow *)left;
    const ScoreRow *b = (const ScoreRow *)right;
    if (a->score < b->score) {
        return -1;
    }
    if (a->score > b->score) {
        return 1;
    }
    if (a->rid < b->rid) {
        return -1;
    }
    if (a->rid > b->rid) {
        return 1;
    }
    return 0;
}

void rank_routes(const Store *store, char (*tokens)[TOKEN_LEN], int count) {
    if (count != 3) {
        puts("ERR ARG");
        return;
    }
    long long requested = 0;
    if (!parse_range(tokens[1], 1, 200, &requested) || !is_mode(tokens[2])) {
        puts("ERR ARG");
        return;
    }
    ScoreRow scored[MAX_ROUTES];
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        scored[total].score = edge_weight(&store->routes[i], tokens[2]);
        scored[total].rid = store->routes[i].rid;
        total += 1;
    }
    qsort(scored, (size_t)total, sizeof(ScoreRow), compare_scores);
    int chosen = total;
    if (requested < (long long)chosen) {
        chosen = (int)requested;
    }
    printf("RANK %d\n", chosen);
    for (int i = 0; i < chosen; i += 1) {
        printf("S %d %d %lld\n", i + 1, scored[i].rid, scored[i].score);
    }
}
