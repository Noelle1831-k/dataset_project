#include "app.h"

static int find_index(Store *state, int node_id) {
    int index = 0;
    while (index < state->node_count) {
        if (state->nodes[index].id == node_id) {
            return index;
        }
        index++;
    }
    return -1;
}

static void erase_at(Store *state, int index) {
    int cursor = index;
    while (cursor < state->node_count - 1) {
        state->nodes[cursor] = state->nodes[cursor + 1];
        cursor++;
    }
    state->node_count--;
}

void history_push(Store *state, const char *kind, int node_id,
                  int cost, int power, const Node *node) {
    Record *record;
    if (state->history_count >= MAX_HISTORY) {
        return;
    }
    record = &state->history[state->history_count];
    strncpy(record->kind, kind, sizeof(record->kind) - 1);
    record->kind[sizeof(record->kind) - 1] = '\0';
    record->id = node_id;
    record->cost = cost;
    record->power = power;
    if (node != NULL) {
        record->node = store_snapshot(node);
    } else {
        memset(&record->node, 0, sizeof(Node));
    }
    state->history_count++;
}

int history_depth(const Store *state) {
    return state->history_count;
}

bool history_undo(Store *state, char *kind_out, int *node_id) {
    Record record;
    int index;
    if (state->history_count == 0) {
        return false;
    }
    state->history_count--;
    record = state->history[state->history_count];
    strncpy(kind_out, record.kind, sizeof(record.kind));
    kind_out[sizeof(record.kind) - 1] = '\0';
    *node_id = record.id;
    if (strcmp(record.kind, "ADD") == 0) {
        index = find_index(state, record.id);
        if (index >= 0) {
            erase_at(state, index);
        }
    } else if (strcmp(record.kind, "UPDATE") == 0) {
        Node *node = store_find(state, record.id);
        if (node == NULL) {
            return false;
        }
        node->cost = record.cost;
        node->power = record.power;
    } else if (strcmp(record.kind, "REMOVE") == 0) {
        if (state->node_count < MAX_NODES) {
            state->nodes[state->node_count] = record.node;
            state->node_count++;
        }
    } else if (strcmp(record.kind, "LEARN") == 0) {
        Node *node = store_find(state, record.id);
        if (node == NULL) {
            return false;
        }
        node->learned = 0;
    } else {
        return false;
    }
    return true;
}

void history_clear(Store *state) {
    state->history_count = 0;
}
