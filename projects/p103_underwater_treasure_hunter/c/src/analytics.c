#include "app.h"

static int median_value(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int ordered[MAX_TREASURES];
    for (int index = 0; index < count; index += 1) {
        ordered[index] = values[index];
    }
    for (int index = 1; index < count; index += 1) {
        int value = ordered[index];
        int position = index;
        while (position > 0 && ordered[position - 1] > value) {
            ordered[position] = ordered[position - 1];
            position -= 1;
        }
        ordered[position] = value;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

static bool better_candidate(const Treasure *candidate, const Treasure *leader) {
    if (candidate->value != leader->value) {
        return candidate->value > leader->value;
    }
    if (candidate->weight != leader->weight) {
        return candidate->weight < leader->weight;
    }
    return strcmp(candidate->id, leader->id) < 0;
}

static int best_collected(const State *state) {
    int best = -1;
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (!state->collected[index]) {
            continue;
        }
        if (best < 0 || better_candidate(&TREASURES[index], &TREASURES[best])) {
            best = index;
        }
    }
    return best;
}

void stats_command(State *state) {
    int values[MAX_TREASURES];
    int count = 0;
    int weight_sum = 0;
    int value_sum = 0;
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (state->collected[index]) {
            const Treasure *item = &TREASURES[index];
            values[count] = item->value;
            count += 1;
            value_sum += item->value;
            weight_sum += item->weight;
        }
    }
    int mean_value = count == 0 ? 0 : value_sum / count;
    int middle_value = median_value(values, count);
    int best = best_collected(state);
    const char *best_id = best < 0 ? "NONE" : TREASURES[best].id;
    printf("STATS actions=%d undos=%d dives=%d scans=%d collected=%d value=%d weight=%d mean=%d median=%d top=%s sites=%d oxygen=%d\n",
           state->ops, state->undos, state->dives, state->scans, count,
           value_sum, weight_sum, mean_value, middle_value, best_id,
           visited_count(state), state->oxygen);
}
