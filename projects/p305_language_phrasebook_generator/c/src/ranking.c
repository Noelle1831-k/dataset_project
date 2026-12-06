#include "app.h"

static const int WEIGHTS[GOAL_COUNT][CAT_COUNT] = {
    {30, 25, 25, 15, 20, 5},
    {12, 14, 10, 11, 9, 20},
    {20, 15, 5, 10, 5, 30},
    {15, 18, 12, 10, 8, 25},
};

static const Store *sort_store = NULL;
static int sort_goal = 0;

int goal_score(const Record *rec, int goal) {
    int slot = category_index(rec->cat);
    if (slot < 0) {
        return 0;
    }
    int weight = WEIGHTS[goal][slot];
    return weight * 10 + rec->mastery * 3 + rec->level * 7;
}

static int compare_rank(const void *pa, const void *pb) {
    int ia = *(const int *)pa;
    int ib = *(const int *)pb;
    const Record *ra = sort_store->items[ia];
    const Record *rb = sort_store->items[ib];
    int sa = goal_score(ra, sort_goal);
    int sb = goal_score(rb, sort_goal);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    int cmp = strcmp(ra->id, rb->id);
    if (cmp < 0) {
        return -1;
    }
    if (cmp > 0) {
        return 1;
    }
    return 0;
}

int ordered_indices(Store *store, int goal, int *out, int cap) {
    int total = 0;
    int i = 0;
    while (i < store->count && total < cap) {
        out[total] = i;
        total += 1;
        i += 1;
    }
    sort_store = store;
    sort_goal = goal;
    if (total > 1) {
        qsort(out, (size_t)total, sizeof(int), compare_rank);
    }
    return total;
}

void do_rank(Store *store, char (*args)[TOKEN_MAX], int nargs) {
    if (nargs != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int k = 0;
    if (!parse_int_token(args[0], &k) || k < 0) {
        printf("ERR ARG\n");
        return;
    }
    int goal = goal_index(args[1]);
    if (goal < 0) {
        printf("ERR GOAL\n");
        return;
    }
    static int order[MAX_PHRASES];
    int total = ordered_indices(store, goal, order, MAX_PHRASES);
    int limit = k < total ? k : total;
    printf("CNT %d\n", limit);
    int pos = 0;
    while (pos < limit) {
        const Record *rec = store->items[order[pos]];
        printf("%d %s %d\n", pos + 1, rec->id, goal_score(rec, goal));
        pos += 1;
    }
}

void do_plan(Store *store, char (*args)[TOKEN_MAX], int nargs) {
    if (nargs != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int goal = goal_index(args[0]);
    if (goal < 0) {
        printf("ERR GOAL\n");
        return;
    }
    int budget = 0;
    if (!parse_int_token(args[1], &budget) || budget < 0) {
        printf("ERR ARG\n");
        return;
    }
    static int order[MAX_PHRASES];
    int total = ordered_indices(store, goal, order, MAX_PHRASES);
    int cost = 0;
    int score = 0;
    int picked = 0;
    int index = 0;
    while (index < total) {
        if (cost >= budget) {
            break;
        }
        const Record *rec = store->items[order[index]];
        index += 1;
        int step = record_cost(rec);
        if (cost + step > budget) {
            continue;
        }
        cost += step;
        score += goal_score(rec, goal);
        picked += 1;
    }
    printf("PLAN %d %d %d\n", picked, cost, score);
    cost = 0;
    index = 0;
    int emitted = 0;
    while (index < total && emitted < picked) {
        if (cost >= budget) {
            break;
        }
        const Record *rec = store->items[order[index]];
        index += 1;
        int step = record_cost(rec);
        if (cost + step > budget) {
            continue;
        }
        cost += step;
        emitted += 1;
        printf("%s\n", rec->id);
    }
}
