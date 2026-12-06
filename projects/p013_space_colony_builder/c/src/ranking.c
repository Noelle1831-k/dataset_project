#include "app.h"

int weight_for_type(int type_id) {
    static const int weights[5] = {50, 40, 30, 20, 10};
    if (type_id < 0 || type_id >= 5) {
        return weights[4];
    }
    return weights[type_id];
}

int structure_score(const Structure *item) {
    return item->level * 1000 + weight_for_type(item->type);
}

static const Structure *find_by_id(const State *state, int structure_id) {
    int index = 0;
    for (index = 0; index < state->structure_count; index += 1) {
        if (state->structures[index].id == structure_id) {
            return &state->structures[index];
        }
    }
    return NULL;
}

int rank_structures(const State *state, int *ids) {
    int count = ordered_ids(state, ids);
    int position = 0;
    for (position = 0; position < count; position += 1) {
        int best = position;
        int scan = position + 1;
        for (scan = position + 1; scan < count; scan += 1) {
            const Structure *candidate = find_by_id(state, ids[scan]);
            const Structure *current = find_by_id(state, ids[best]);
            if (candidate == NULL || current == NULL) {
                continue;
            }
            if (structure_score(candidate) > structure_score(current)) {
                best = scan;
            } else if (structure_score(candidate) == structure_score(current)
                       && candidate->id < current->id) {
                best = scan;
            }
        }
        if (best != position) {
            int swap = ids[position];
            ids[position] = ids[best];
            ids[best] = swap;
        }
    }
    return count;
}
