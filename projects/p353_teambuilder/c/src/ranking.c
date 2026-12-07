#include "app.h"

static int role_weight(const char *role) {
    if (strcmp(role, "FWD") == 0) {
        return 3;
    }
    if (strcmp(role, "MID") == 0) {
        return 2;
    }
    if (strcmp(role, "DEF") == 0) {
        return 2;
    }
    return 3;
}

int group_mean(const State *state, const char *role_a, const char *role_b) {
    int total = 0;
    int weight = 0;
    for (int index = 0; index < state->roster_count; index += 1) {
        const Athlete *athlete = &state->roster[index];
        bool selected = strcmp(athlete->role, role_a) == 0 ||
                        strcmp(athlete->role, role_b) == 0;
        if (!selected) {
            continue;
        }
        int w = role_weight(athlete->role);
        total += athlete->skill * w;
        weight += w;
    }
    if (weight == 0) {
        return 0;
    }
    return total / weight;
}

int attack_rating(const State *state) {
    return group_mean(state, "FWD", "MID");
}

int defense_rating(const State *state) {
    return group_mean(state, "DEF", "GK");
}

int athlete_rating(const Athlete *athlete) {
    return athlete->skill * 3 + athlete->matches * 2;
}

static int rank_compare(const void *left, const void *right) {
    const Athlete *a = (const Athlete *)left;
    const Athlete *b = (const Athlete *)right;
    int rating_a = athlete_rating(a);
    int rating_b = athlete_rating(b);
    if (rating_a != rating_b) {
        return rating_a > rating_b ? -1 : 1;
    }
    if (a->skill != b->skill) {
        return a->skill > b->skill ? -1 : 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void rank_lines(const State *state, int limit, char *out, int cap) {
    Athlete ordered[CAPACITY];
    for (int index = 0; index < state->roster_count; index += 1) {
        ordered[index] = state->roster[index];
    }
    qsort(ordered, (size_t)state->roster_count, sizeof(Athlete), rank_compare);
    int cap_limit = limit;
    if (cap_limit > CAPACITY) {
        cap_limit = CAPACITY;
    }
    int position = 1;
    int index = 0;
    while (index < state->roster_count && index < cap_limit) {
        out_append(out, cap, "RANK %d %d %s %d", position, ordered[index].id,
                   ordered[index].name, athlete_rating(&ordered[index]));
        position += 1;
        index += 1;
    }
    out_append(out, cap, "END %d", position - 1);
}

int top_rating(const State *state) {
    int best = 0;
    for (int index = 0; index < state->roster_count; index += 1) {
        int value = athlete_rating(&state->roster[index]);
        if (value > best) {
            best = value;
        }
    }
    return best;
}
