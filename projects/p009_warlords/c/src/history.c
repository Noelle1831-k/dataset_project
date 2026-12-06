#include "app.h"

static World history_snapshots[MAX_HISTORY];
static int history_size = 0;

void history_record(World *world) {
    if (history_size >= MAX_HISTORY) {
        for (int index = 1; index < MAX_HISTORY; index += 1) {
            history_snapshots[index - 1] = history_snapshots[index];
        }
        history_size -= 1;
    }
    store_copy(&history_snapshots[history_size], world);
    history_size += 1;
}

void history_clear(void) {
    history_size = 0;
}

int history_depth(void) {
    return history_size;
}

Result history_undo(World *world, char tokens[][TOKEN_LEN], int count) {
    Result result;
    if (count != 2) {
        result.ok = 0;
        snprintf(result.message, sizeof(result.message), "ARGS");
        return result;
    }
    int steps = 0;
    if (!parser_parse_bounded(tokens[1], 1, MAX_HISTORY, &steps)) {
        result.ok = 0;
        snprintf(result.message, sizeof(result.message), "TROOPS");
        return result;
    }
    if (steps > history_size) {
        result.ok = 0;
        snprintf(result.message, sizeof(result.message), "NO_HISTORY");
        return result;
    }
    for (int step = 0; step < steps; step += 1) {
        history_size -= 1;
        store_copy(world, &history_snapshots[history_size]);
    }
    result.ok = 1;
    snprintf(result.message, sizeof(result.message), "UNDO %d", steps);
    return result;
}
