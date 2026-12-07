#include "app.h"

void command_query(int argc, char tokens[][TOKEN_LEN], const State *state) {
    if (!state->initialized) {
        printf("ERR NOINIT\n");
        return;
    }
    if (argc != 4) {
        printf("ERR ARGS\n");
        return;
    }
    int limit = 0;
    int max_distance = 0;
    int min_priority = 0;
    if (!parse_integer(tokens[1], &limit) ||
        !parse_integer(tokens[2], &max_distance) ||
        !parse_integer(tokens[3], &min_priority)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!within(limit, 1, 64) || !within(max_distance, 1, 1500)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!within(min_priority, 1, 100)) {
        printf("ERR RANGE\n");
        return;
    }
    Target selected[MAX_TARGETS];
    int count = 0;
    int index = 0;
    while (index < state->target_count) {
        Target target = state->targets[index];
        if (target.status == ACTIVE && target.distance <= max_distance &&
            target.priority >= min_priority) {
            selected[count] = target;
            count += 1;
        }
        index += 1;
    }
    sort_targets(selected, count);
    if (count > limit) {
        count = limit;
    }
    printf("RESULT %d\n", count);
    index = 0;
    while (index < count) {
        printf("RANK %d %s %d\n", index + 1, selected[index].id,
               rank_score(&selected[index]));
        index += 1;
    }
}
