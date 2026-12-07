#include "app.h"

int collect_flow(State *state, int origin_slot, int depth, FlowNode *items) {
    Store *store = &state->store;
    int len = store->len;
    if (len == 0) {
        return 0;
    }
    int *queue_slot = (int *)calloc((size_t)len, sizeof(int));
    int *queue_dist = (int *)calloc((size_t)len, sizeof(int));
    bool *seen = (bool *)calloc((size_t)len, sizeof(bool));
    int *scratch = (int *)calloc((size_t)len, sizeof(int));
    if (queue_slot == NULL || queue_dist == NULL || seen == NULL ||
        scratch == NULL) {
        fprintf(stderr, "ERR MEMORY\n");
        exit(1);
    }
    int head = 0;
    int tail = 0;
    queue_slot[tail] = origin_slot;
    queue_dist[tail] = 0;
    tail += 1;
    seen[origin_slot] = true;
    int count = 0;
    while (head < tail) {
        int current = queue_slot[head];
        int distance = queue_dist[head];
        head += 1;
        if (distance >= depth) {
            continue;
        }
        int found = neighbors_at(state, current, scratch);
        for (int index = 0; index < found; index++) {
            int other = scratch[index];
            if (seen[other]) {
                continue;
            }
            seen[other] = true;
            Note *note = note_at(state, other);
            if (note == NULL) {
                continue;
            }
            int node_degree = degree_of(state, note->id);
            FlowNode *node = &items[count];
            snprintf(node->id, sizeof(node->id), "%s", note->id);
            node->depth = distance + 1;
            node->score = flow_score(note, node_degree);
            node->degree = node_degree;
            node->priority = note->priority;
            count += 1;
            queue_slot[tail] = other;
            queue_dist[tail] = distance + 1;
            tail += 1;
        }
    }
    free(queue_slot);
    free(queue_dist);
    free(seen);
    free(scratch);
    return count;
}

void cmd_flow(State *state, char **args, int argc) {
    if (argc != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *origin = args[0];
    if (!valid_id(origin)) {
        printf("ERR ID\n");
        return;
    }
    int depth = 0;
    if (!parse_depth(args[1], &depth)) {
        printf("ERR DEPTH\n");
        return;
    }
    if (!has_note(state, origin)) {
        printf("ERR NO_NOTE\n");
        return;
    }
    int capacity = state->store.len > 0 ? state->store.len : 1;
    FlowNode *items = (FlowNode *)calloc((size_t)capacity, sizeof(FlowNode));
    if (items == NULL) {
        fprintf(stderr, "ERR MEMORY\n");
        exit(1);
    }
    int origin_slot = slot_of(state, origin);
    int count = collect_flow(state, origin_slot, depth, items);
    sort_flow(items, count);
    printf("FLOW %d\n", count);
    for (int index = 0; index < count; index++) {
        FlowNode *node = &items[index];
        printf("NODE %s %d %d %d %d\n", node->id, node->depth, node->score,
               node->degree, node->priority);
    }
    free(items);
}
