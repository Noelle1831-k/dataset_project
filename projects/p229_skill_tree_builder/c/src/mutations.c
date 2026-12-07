#include "app.h"

static const char *add_record(Store *state, int node_id, const char *name,
                              int cost, int power, int prereq) {
    Node node;
    node.id = node_id;
    strncpy(node.name, name, MAX_NAME - 1);
    node.name[MAX_NAME - 1] = '\0';
    node.cost = cost;
    node.power = power;
    node.prereq = prereq;
    node.learned = 0;
    node.order = state->next_order;
    state->next_order++;
    state->nodes[state->node_count] = node;
    state->node_count++;
    history_push(state, "ADD", node_id, 0, 0, NULL);
    return NULL;
}

const char *mutations_add(Store *state, int node_id, const char *name,
                          int cost, int power, int prereq) {
    if (store_find(state, node_id) != NULL) {
        return "DUP";
    }
    if (prereq != 0 && store_find(state, prereq) == NULL) {
        return "PREREQ";
    }
    return add_record(state, node_id, name, cost, power, prereq);
}

const char *mutations_update(Store *state, int node_id, int cost, int power) {
    Node *node = store_find(state, node_id);
    if (node == NULL) {
        return "ID";
    }
    if (node->learned) {
        return "STATE";
    }
    history_push(state, "UPDATE", node_id, node->cost, node->power, NULL);
    node->cost = cost;
    node->power = power;
    return NULL;
}

const char *mutations_remove(Store *state, int node_id) {
    Node *node = store_find(state, node_id);
    int index;
    int scan;
    if (node == NULL) {
        return "ID";
    }
    if (node->learned) {
        return "STATE";
    }
    for (scan = 0; scan < state->node_count; scan++) {
        if (state->nodes[scan].prereq == node_id) {
            return "DEPEND";
        }
    }
    index = (int)(node - state->nodes);
    Node saved = store_snapshot(node);
    history_push(state, "REMOVE", node_id, 0, 0, &saved);
    for (scan = index; scan < state->node_count - 1; scan++) {
        state->nodes[scan] = state->nodes[scan + 1];
    }
    state->node_count--;
    return NULL;
}

const char *mutations_learn(Store *state, int node_id) {
    Node *node = store_find(state, node_id);
    if (node == NULL) {
        return "ID";
    }
    if (node->learned) {
        return "STATE";
    }
    if (node->prereq != 0) {
        Node *parent = store_find(state, node->prereq);
        if (parent == NULL || !parent->learned) {
            return "PREREQ";
        }
    }
    if (node->cost > store_remaining_points(state)) {
        return "POINTS";
    }
    history_push(state, "LEARN", node_id, 0, 0, NULL);
    node->learned = 1;
    return NULL;
}

int mutations_ready(Store *state, int *ids) {
    int count = 0;
    int index;
    for (index = 0; index < state->node_count; index++) {
        Node *node = &state->nodes[index];
        if (node->learned) {
            continue;
        }
        if (node->prereq == 0) {
            ids[count] = node->id;
            count++;
            continue;
        }
        Node *parent = store_find(state, node->prereq);
        if (parent != NULL && parent->learned) {
            ids[count] = node->id;
            count++;
        }
    }
    return count;
}
