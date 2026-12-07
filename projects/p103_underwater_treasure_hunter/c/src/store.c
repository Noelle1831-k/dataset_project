#include "app.h"

const Site SITES[MAX_SITES] = {
    {"S1", 20, 1},
    {"S2", 45, 2},
    {"S3", 70, 3},
    {"S4", 90, 4},
    {"S5", 30, 0}
};

const Treasure TREASURES[MAX_TREASURES] = {
    {"T01", "S1", 120, 4},
    {"T02", "S1", 80, 2},
    {"T03", "S2", 300, 7},
    {"T04", "S2", 150, 3},
    {"T05", "S3", 500, 10},
    {"T06", "S3", 210, 5},
    {"T07", "S4", 800, 15},
    {"T08", "S4", 400, 8},
    {"T09", "S5", 60, 1},
    {"T10", "S5", 300, 6},
    {"T11", "S4", 300, 7}
};

void init_state(State *state, int oxygen, int capacity) {
    state->initialized = 1;
    state->oxygen = oxygen;
    state->capacity = capacity;
    state->current = -1;
    state->score = 0;
    state->ops = 0;
    state->undos = 0;
    state->dives = 0;
    state->scans = 0;
    state->history_count = 0;
    for (int index = 0; index < MAX_SITES; index += 1) {
        state->visits[index] = 0;
    }
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        state->revealed[index] = 0;
        state->collected[index] = 0;
    }
}

int find_site(const char *site_id) {
    for (int index = 0; index < MAX_SITES; index += 1) {
        if (strcmp(SITES[index].id, site_id) == 0) {
            return index;
        }
    }
    return -1;
}

int find_treasure(const char *treasure_id) {
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (strcmp(TREASURES[index].id, treasure_id) == 0) {
            return index;
        }
    }
    return -1;
}

int used_weight(const State *state) {
    int total = 0;
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (state->collected[index]) {
            total += TREASURES[index].weight;
        }
    }
    return total;
}

int visited_count(const State *state) {
    int total = 0;
    for (int index = 0; index < MAX_SITES; index += 1) {
        if (state->visits[index] > 0) {
            total += 1;
        }
    }
    return total;
}

int available_count(const State *state, int site_index) {
    int total = 0;
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (strcmp(TREASURES[index].site, SITES[site_index].id) == 0) {
            if (state->revealed[index] && !state->collected[index]) {
                total += 1;
            }
        }
    }
    return total;
}

const char *site_state_name(const State *state, int index) {
    if (state->current == index) {
        return "CURRENT";
    }
    if (state->visits[index] > 0) {
        return "VISITED";
    }
    return "UNSEEN";
}

const char *treasure_state_name(const State *state, int index) {
    if (state->collected[index]) {
        return "COLLECTED";
    }
    if (state->revealed[index]) {
        return "REVEALED";
    }
    return "HIDDEN";
}

void take_snapshot(const State *state, Snapshot *snapshot) {
    snapshot->oxygen = state->oxygen;
    snapshot->current = state->current;
    snapshot->score = state->score;
    snapshot->ops = state->ops;
    snapshot->dives = state->dives;
    snapshot->scans = state->scans;
    for (int index = 0; index < MAX_SITES; index += 1) {
        snapshot->visits[index] = state->visits[index];
    }
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        snapshot->revealed[index] = state->revealed[index];
        snapshot->collected[index] = state->collected[index];
    }
}

void restore_snapshot(State *state, const Snapshot *snapshot) {
    state->oxygen = snapshot->oxygen;
    state->current = snapshot->current;
    state->score = snapshot->score;
    state->ops = snapshot->ops;
    state->dives = snapshot->dives;
    state->scans = snapshot->scans;
    for (int index = 0; index < MAX_SITES; index += 1) {
        state->visits[index] = snapshot->visits[index];
    }
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        state->revealed[index] = snapshot->revealed[index];
        state->collected[index] = snapshot->collected[index];
    }
}
