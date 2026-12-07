#include "app.h"

Store g_store;

void store_reset(Store *state, const char *label, int points) {
    state->initialized = true;
    strncpy(state->label, label, MAX_NAME - 1);
    state->label[MAX_NAME - 1] = '\0';
    state->total = points;
    state->node_count = 0;
    state->next_order = 0;
    state->history_count = 0;
}

Node *store_find(Store *state, int node_id) {
    int index = 0;
    while (index < state->node_count) {
        if (state->nodes[index].id == node_id) {
            return &state->nodes[index];
        }
        index++;
    }
    return NULL;
}

int store_node_count(const Store *state) {
    return state->node_count;
}

int store_learned_count(const Store *state) {
    int count = 0;
    int index;
    for (index = 0; index < state->node_count; index++) {
        if (state->nodes[index].learned) {
            count++;
        }
    }
    return count;
}

int store_used_points(const Store *state) {
    int total = 0;
    int index;
    for (index = 0; index < state->node_count; index++) {
        if (state->nodes[index].learned) {
            total += state->nodes[index].cost;
        }
    }
    return total;
}

int store_remaining_points(const Store *state) {
    return state->total - store_used_points(state);
}

Node store_snapshot(const Node *node) {
    Node copy = *node;
    return copy;
}
