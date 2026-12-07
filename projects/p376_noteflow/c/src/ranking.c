#include "app.h"

int flow_score(const Note *note, int node_degree) {
    int priority = note->priority;
    return priority * 3 + node_degree * 5;
}

static int flow_cmp(const void *left, const void *right) {
    const FlowNode *a = (const FlowNode *)left;
    const FlowNode *b = (const FlowNode *)right;
    if (a->depth != b->depth) {
        return a->depth - b->depth;
    }
    if (a->score != b->score) {
        return b->score - a->score;
    }
    return strcmp(a->id, b->id);
}

void sort_flow(FlowNode *items, int count) {
    if (count > 1) {
        qsort(items, (size_t)count, sizeof(FlowNode), flow_cmp);
    }
}

void pick_hub(State *state, char *out_id, int *out_degree) {
    Store *store = &state->store;
    snprintf(out_id, MAX_ID + 1, "-");
    *out_degree = 0;
    bool have_best = false;
    for (int slot = 0; slot < store->len; slot++) {
        if (!store->slots[slot].alive) {
            continue;
        }
        Note *note = &store->slots[slot];
        int node_degree = degree_of(state, note->id);
        if (!have_best || node_degree > *out_degree) {
            snprintf(out_id, MAX_ID + 1, "%s", note->id);
            *out_degree = node_degree;
            have_best = true;
        } else if (node_degree == *out_degree &&
                   strcmp(note->id, out_id) < 0) {
            snprintf(out_id, MAX_ID + 1, "%s", note->id);
        }
    }
}
