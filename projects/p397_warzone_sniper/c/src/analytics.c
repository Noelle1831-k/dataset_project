#include "app.h"

int median_distance(const State *state) {
    if (state->target_count == 0) {
        return 0;
    }
    int distances[MAX_TARGETS];
    int index = 0;
    while (index < state->target_count) {
        distances[index] = state->targets[index].distance;
        index += 1;
    }
    int outer = 0;
    while (outer < state->target_count - 1) {
        int inner = outer + 1;
        while (inner < state->target_count) {
            if (distances[inner] < distances[outer]) {
                int swap = distances[outer];
                distances[outer] = distances[inner];
                distances[inner] = swap;
            }
            inner += 1;
        }
        outer += 1;
    }
    int middle = state->target_count / 2;
    if (state->target_count % 2 == 1) {
        return distances[middle];
    }
    return (distances[middle - 1] + distances[middle]) / 2;
}

void command_stats(int argc, char tokens[][TOKEN_LEN], const State *state) {
    (void)tokens;
    if (argc != 1) {
        printf("ERR ARGS\n");
        return;
    }
    int total = state->target_count;
    int sum_priority = 0;
    int sum_distance = 0;
    int index = 0;
    while (index < total) {
        sum_priority += state->targets[index].priority;
        sum_distance += state->targets[index].distance;
        index += 1;
    }
    int priority_mean = total > 0 ? sum_priority / total : 0;
    int distance_mean = total > 0 ? sum_distance / total : 0;
    const Target *best = best_active(state);
    const char *best_id = best != NULL ? best->id : "-";
    printf("STATS total=%d active=%d neutralized=%d shots=%d hits=%d ",
           total, active_count(state), neutralized_count(state), state->shots,
           state->hits);
    printf("ammo=%d alert=%d score=%d failed=%d\n", state->ammo, state->alert,
           state->score, state->failed);
    printf("AGG value_total=%d active_value=%d priority_mean=%d ",
           value_total(state), active_value(state), priority_mean);
    printf("distance_mean=%d median_distance=%d top=%s\n", distance_mean,
           median_distance(state), best_id);
}
