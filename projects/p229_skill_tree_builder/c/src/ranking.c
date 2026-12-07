#include "app.h"

static bool better(const Node *left, const Node *right) {
    if (left->power != right->power) {
        return left->power > right->power;
    }
    if (left->cost != right->cost) {
        return left->cost < right->cost;
    }
    return left->id < right->id;
}

int ranking_learned(Store *state, int *ids, int limit) {
    Node *items[MAX_NODES];
    int count = 0;
    int index;
    for (index = 0; index < state->node_count; index++) {
        if (state->nodes[index].learned) {
            items[count] = &state->nodes[index];
            count++;
        }
    }
    for (index = 1; index < count; index++) {
        Node *current = items[index];
        int cursor = index - 1;
        while (cursor >= 0 && better(current, items[cursor])) {
            items[cursor + 1] = items[cursor];
            cursor--;
        }
        items[cursor + 1] = current;
    }
    if (limit < count) {
        count = limit;
    }
    for (index = 0; index < count; index++) {
        ids[index] = items[index]->id;
    }
    return count;
}
