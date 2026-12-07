#include "app.h"

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

int weight_score(const Idea *idea) {
    return idea->weight * 10;
}

int idea_score(const Store *store, const Idea *idea) {
    return weight_score(idea) + inbound_strength(store, idea->id) * 3;
}

int rank_page(const Store *store, int page, int limit, const char *kind,
              RankRow *rows, int capacity) {
    Idea candidates[IDEA_CAP];
    int count = ideas_on_page((Store *)store, page, candidates, IDEA_CAP);
    int found = 0;
    for (int i = 0; i < count && found < capacity; i += 1) {
        if (strcmp(kind, "*") != 0 && strcmp(candidates[i].kind, kind) != 0) {
            continue;
        }
        rows[found].id = candidates[i].id;
        rows[found].score = idea_score(store, &candidates[i]);
        found += 1;
    }
    qsort(rows, (size_t)found, sizeof(RankRow), compare_rows);
    if (found > limit) {
        found = limit;
    }
    return found;
}

void print_rank(Store *store, int page, int limit, const char *kind) {
    RankRow rows[IDEA_CAP];
    int count = rank_page(store, page, limit, kind, rows, IDEA_CAP);
    printf("RANK %d\n", count);
    for (int i = 0; i < count; i += 1) {
        printf("ITEM %d %d\n", rows[i].id, rows[i].score);
    }
}
