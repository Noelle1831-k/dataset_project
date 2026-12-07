#include "app.h"

static const Game *g_sort_game = NULL;

static int compare_ships(const void *left, const void *right) {
    const Ship *a = (const Ship *)left;
    const Ship *b = (const Ship *)right;
    int power_a = ship_power(g_sort_game, a);
    int power_b = ship_power(g_sort_game, b);
    if (power_a != power_b) {
        return power_a > power_b ? -1 : 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

static int compare_colonies(const void *left, const void *right) {
    const Colony *a = (const Colony *)left;
    const Colony *b = (const Colony *)right;
    long long income_a = colony_income(a);
    long long income_b = colony_income(b);
    if (income_a != income_b) {
        return income_a > income_b ? -1 : 1;
    }
    if (a->pid < b->pid) {
        return -1;
    }
    if (a->pid > b->pid) {
        return 1;
    }
    return 0;
}

void rank_ships(const Game *game, const Ship *input, int count, Ship *out) {
    for (int i = 0; i < count; i += 1) {
        out[i] = input[i];
    }
    g_sort_game = game;
    qsort(out, (size_t)count, sizeof(Ship), compare_ships);
    g_sort_game = NULL;
}

int top_ships(const Game *game, const Ship *input, int count, int limit, Ship *out) {
    Ship ordered[MAX_SHIPS];
    rank_ships(game, input, count, ordered);
    int take = count;
    if (limit < take) {
        take = limit;
    }
    for (int i = 0; i < take; i += 1) {
        out[i] = ordered[i];
    }
    return take;
}

void rank_colonies(const Colony *input, int count, Colony *out) {
    for (int i = 0; i < count; i += 1) {
        out[i] = input[i];
    }
    qsort(out, (size_t)count, sizeof(Colony), compare_colonies);
}

void tech_rows(const Game *game, int rows[3][4]) {
    const Tech *table = tech_table();
    for (int tid = 1; tid <= 3; tid += 1) {
        int level = tech_level(game, tid);
        rows[tid - 1][0] = tid;
        rows[tid - 1][1] = 0;
        rows[tid - 1][2] = level;
        rows[tid - 1][3] = level * table[tid - 1].bonus;
    }
}
