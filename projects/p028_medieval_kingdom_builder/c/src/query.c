#include "app.h"

static int compare_name(const void *left, const void *right) {
    const Building *a = (const Building *)left;
    const Building *b = (const Building *)right;
    return strcmp(a->name, b->name);
}

static int compare_kind(const void *left, const void *right) {
    const Building *a = (const Building *)left;
    const Building *b = (const Building *)right;
    int order_a = kind_order(a->kind);
    int order_b = kind_order(b->kind);
    if (order_a != order_b) {
        return order_a < order_b ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

const Building *find_top(const Kingdom *kingdom, Scorer scorer) {
    const Building *best = NULL;
    long long best_score = -1;
    int i = 0;
    while (i < kingdom->count) {
        const Building *row = &kingdom->buildings[i];
        long long value = scorer(row);
        if (value > best_score) {
            best = row;
            best_score = value;
        } else if (value == best_score && best != NULL && strcmp(row->name, best->name) < 0) {
            best = row;
        }
        i += 1;
    }
    return best;
}

void print_state(const Kingdom *kingdom, long long score) {
    printf("STATE tick=%lld gold=%lld food=%lld stone=%lld prestige=%lld defense=%lld army=%lld buildings=%d score=%lld\n",
           kingdom->tick, kingdom->gold, kingdom->food, kingdom->stone, kingdom->prestige,
           kingdom->defense, kingdom->army, kingdom->count, score);
}

void print_list(const Kingdom *kingdom, Scorer scorer) {
    Building rows[MAX_BUILDINGS];
    int count = kingdom->count;
    int i = 0;
    while (i < count) {
        rows[i] = kingdom->buildings[i];
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(Building), compare_name);
    i = 0;
    while (i < count) {
        printf("LIST %s %s L%lld score=%lld\n", rows[i].name, rows[i].kind, rows[i].level,
               scorer(&rows[i]));
        i += 1;
    }
    printf("END count=%d\n", count);
}

void print_types(const Kingdom *kingdom) {
    Building rows[MAX_BUILDINGS];
    int count = kingdom->count;
    int i = 0;
    while (i < count) {
        rows[i] = kingdom->buildings[i];
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(Building), compare_kind);
    int index = 0;
    while (index < count) {
        char kind[16];
        strncpy(kind, rows[index].kind, sizeof(kind) - 1);
        kind[sizeof(kind) - 1] = '\0';
        int seen = 0;
        long long levels = 0;
        int cursor = index;
        while (cursor < count && strcmp(rows[cursor].kind, kind) == 0) {
            seen += 1;
            levels += rows[cursor].level;
            cursor += 1;
        }
        printf("TYPE %s count=%d levels=%lld\n", kind, seen, levels);
        index = cursor;
    }
}
