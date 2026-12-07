#include "app.h"

int ranking_score(const Unit *unit) {
    int bonus = 0;
    if (unit->role == ROLE_TANK) {
        bonus = 10;
    } else if (unit->role == ROLE_DPS) {
        bonus = 25;
    } else if (unit->role == ROLE_SUPPORT) {
        bonus = 20;
    }
    return 3 * unit->power + 2 * unit->armor + unit->hp / 10 + bonus;
}

static int ranking_compare(const void *left, const void *right) {
    Unit *a = *(Unit **)left;
    Unit *b = *(Unit **)right;
    int score_a = ranking_score(a);
    int score_b = ranking_score(b);
    if (score_a != score_b) {
        return score_b - score_a;
    }
    if (a->uid < b->uid) {
        return -1;
    }
    if (a->uid > b->uid) {
        return 1;
    }
    return 0;
}

int ranking_rows(State *state, int limit, int role, int use_role, int min_power,
                 Unit **result, int capacity) {
    Unit *filtered[ROSTER_CAP];
    int found = query_filtered(state, role, use_role, min_power, filtered, ROSTER_CAP);
    qsort(filtered, (size_t)found, sizeof(Unit *), ranking_compare);
    int rows = 0;
    while (rows < found && rows < limit && rows < capacity) {
        result[rows] = filtered[rows];
        rows += 1;
    }
    return rows;
}
