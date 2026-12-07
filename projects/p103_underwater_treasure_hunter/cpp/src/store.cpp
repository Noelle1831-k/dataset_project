#include "app.hpp"

const Site SITES[5] = {
    {"S1", 20, 1},
    {"S2", 45, 2},
    {"S3", 70, 3},
    {"S4", 90, 4},
    {"S5", 30, 0}
};
const int SITE_COUNT = 5;

const Treasure TREASURES[11] = {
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
const int TREASURE_COUNT = 11;

State createState(int oxygen, int capacity) {
    State state;
    state.initialized = true;
    state.oxygen = oxygen;
    state.capacity = capacity;
    state.current = -1;
    state.score = 0;
    state.ops = 0;
    state.undos = 0;
    state.dives = 0;
    state.scans = 0;
    state.visits.assign(SITE_COUNT, 0);
    state.revealed.assign(TREASURE_COUNT, 0);
    state.collected.assign(TREASURE_COUNT, 0);
    state.history.clear();
    return state;
}

int findSite(const std::string &id) {
    for (int index = 0; index < SITE_COUNT; index += 1) {
        if (SITES[index].id == id) {
            return index;
        }
    }
    return -1;
}

int findTreasure(const std::string &id) {
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (TREASURES[index].id == id) {
            return index;
        }
    }
    return -1;
}

int usedWeight(const State &state) {
    int total = 0;
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (state.collected[index]) {
            total += TREASURES[index].weight;
        }
    }
    return total;
}

int visitedCount(const State &state) {
    int total = 0;
    for (int index = 0; index < SITE_COUNT; index += 1) {
        if (state.visits[index] > 0) {
            total += 1;
        }
    }
    return total;
}

int availableCount(const State &state, int site_index) {
    int total = 0;
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (TREASURES[index].site == SITES[site_index].id) {
            if (state.revealed[index] && !state.collected[index]) {
                total += 1;
            }
        }
    }
    return total;
}

std::string siteStateName(const State &state, int index) {
    if (state.current == index) {
        return "CURRENT";
    }
    if (state.visits[index] > 0) {
        return "VISITED";
    }
    return "UNSEEN";
}

std::string treasureStateName(const State &state, int index) {
    if (state.collected[index]) {
        return "COLLECTED";
    }
    if (state.revealed[index]) {
        return "REVEALED";
    }
    return "HIDDEN";
}

Snapshot snapshotState(const State &state) {
    Snapshot snapshot;
    snapshot.oxygen = state.oxygen;
    snapshot.current = state.current;
    snapshot.score = state.score;
    snapshot.ops = state.ops;
    snapshot.dives = state.dives;
    snapshot.scans = state.scans;
    snapshot.visits = state.visits;
    snapshot.revealed = state.revealed;
    snapshot.collected = state.collected;
    return snapshot;
}

void restoreState(State &state, const Snapshot &snapshot) {
    state.oxygen = snapshot.oxygen;
    state.current = snapshot.current;
    state.score = snapshot.score;
    state.ops = snapshot.ops;
    state.dives = snapshot.dives;
    state.scans = snapshot.scans;
    state.visits = snapshot.visits;
    state.revealed = snapshot.revealed;
    state.collected = snapshot.collected;
}
