#include "app.h"

static int compare_rid(const void *left, const void *right) {
    const Racer *a = (const Racer *)left;
    const Racer *b = (const Racer *)right;
    if (a->rid < b->rid) {
        return -1;
    }
    if (a->rid > b->rid) {
        return 1;
    }
    return 0;
}

Racer *query_one(RaceState *state, int rid) {
    return store_find_racer(state, rid);
}

void query_print_racer(const Racer *racer) {
    char line[200];
    int status = racer->finished ? 1 : 0;
    snprintf(line, sizeof(line), "RACER %d %s %d %d %d %d",
             racer->rid, racer->name, racer->progress, racer->stamina,
             status, racer->finish_tick);
    printf("%s\n", line);
}

int query_matching(const RaceState *state, int minimum, Racer *selected) {
    int count = 0;
    for (int index = 0; index < state->racer_count; index += 1) {
        if (state->racers[index].progress >= minimum) {
            selected[count] = state->racers[index];
            count += 1;
        }
    }
    qsort(selected, (size_t)count, sizeof(Racer), compare_rid);
    return count;
}

int query_all(const RaceState *state, int minimum) {
    Racer selected[MAX_CAPACITY];
    int count = query_matching(state, minimum, selected);
    printf("COUNT %d\n", count);
    for (int index = 0; index < count; index += 1) {
        query_print_racer(&selected[index]);
    }
    return count;
}
