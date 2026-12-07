#include "app.hpp"

using namespace std;

State create_state() {
    State state;
    state.initialized = false;
    state.wind = 0;
    state.visibility = 100;
    state.ammo = 10;
    state.alert = 0;
    state.score = 0;
    state.shots = 0;
    state.hits = 0;
    state.failed = 0;
    state.targets.clear();
    return state;
}

void reset_state(State &state) {
    state = create_state();
}

int find_target(const State &state, const string &target_id) {
    for (size_t index = 0; index < state.targets.size(); index += 1) {
        if (state.targets[index].id == target_id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

int add_target(State &state, const string &target_id, int priority,
               int distance, int value) {
    if (static_cast<int>(state.targets.size()) >= MAX_TARGETS) {
        return -1;
    }
    Target target;
    target.id = target_id;
    target.priority = priority;
    target.distance = distance;
    target.value = value;
    target.status = ACTIVE;
    state.targets.push_back(target);
    return static_cast<int>(state.targets.size()) - 1;
}

int active_count(const State &state) {
    int total = 0;
    for (const Target &target : state.targets) {
        if (target.status == ACTIVE) {
            total += 1;
        }
    }
    return total;
}

int neutralized_count(const State &state) {
    int total = 0;
    for (const Target &target : state.targets) {
        if (target.status == NEUTRALIZED) {
            total += 1;
        }
    }
    return total;
}

int value_total(const State &state) {
    int total = 0;
    for (const Target &target : state.targets) {
        total += target.value;
    }
    return total;
}

int active_value(const State &state) {
    int total = 0;
    for (const Target &target : state.targets) {
        if (target.status == ACTIVE) {
            total += target.value;
        }
    }
    return total;
}
