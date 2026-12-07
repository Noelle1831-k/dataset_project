#include "app.h"

static const int MAX_RANK = 500;

int rank_before(const Unit *left, const Unit *right) {
    if (left->kills != right->kills) {
        return left->kills > right->kills;
    }
    if (left->hp != right->hp) {
        return left->hp > right->hp;
    }
    return strcmp(left->uid, right->uid) < 0;
}

static int compare_rank(const void *left, const void *right) {
    const Unit *a = *(const Unit **)left;
    const Unit *b = *(const Unit **)right;
    if (rank_before(a, b)) {
        return -1;
    }
    if (rank_before(b, a)) {
        return 1;
    }
    return 0;
}

void cmd_rank(Arena *arena, const Tokens *tokens) {
    if (!arena->initialized) {
        printf("ERR NO_STATE\n");
        return;
    }
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int limit = 0;
    if (!parse_ranged(tokens->text[1], 1, MAX_RANK, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    const Unit *ranked[MAX_UNITS];
    int count = 0;
    for (int i = 0; i < arena->count; i += 1) {
        ranked[count] = &arena->units[i];
        count += 1;
    }
    qsort(ranked, (size_t)count, sizeof(const Unit *), compare_rank);
    int shown = count;
    if (limit < shown) {
        shown = limit;
    }
    printf("OK RANK %d\n", shown);
    int position = 0;
    while (position < shown) {
        const Unit *unit = ranked[position];
        printf("%d %s %d %d %d\n", position + 1, unit->uid, unit->kills,
               unit->hp, unit->atk);
        position += 1;
    }
}
