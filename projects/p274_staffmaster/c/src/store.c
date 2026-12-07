#include "app.h"

State fresh_state(int capacity, int budget) {
    State state;
    memset(&state, 0, sizeof(state));
    state.capacity = capacity;
    state.budget = budget;
    state.ready = true;
    return state;
}

int find_employee(const State *state, const char *eid) {
    int i = 0;
    while (i < state->count) {
        if (strcmp(state->employees[i].eid, eid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

void add_employee(State *state, const Employee *employee) {
    if (state->count >= MAX_EMPLOYEES) {
        return;
    }
    state->employees[state->count] = *employee;
    state->count += 1;
}

void remove_at(State *state, int index) {
    int i = index;
    while (i + 1 < state->count) {
        state->employees[i] = state->employees[i + 1];
        i += 1;
    }
    state->count -= 1;
}

int payroll_total(const State *state) {
    int total = 0;
    int i = 0;
    while (i < state->count) {
        total += state->employees[i].salary;
        i += 1;
    }
    return total;
}
