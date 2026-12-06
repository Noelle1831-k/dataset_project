#include "app.h"

static int compare_target_id(const void *left_ptr, const void *right_ptr) {
    const Target *left = *(const Target *const *)left_ptr;
    const Target *right = *(const Target *const *)right_ptr;
    return strcmp(left->id, right->id);
}

void run_query(const GameState *state, const char *zone, const char *status,
               int min_value, char *out) {
    const Target *matches[MAX_TARGETS];
    int count = 0;
    int i = 0;
    while (i < state->target_count) {
        const Target *target = &state->targets[i];
        i += 1;
        if (strcmp(zone, "-") != 0 && strcmp(target->zone, zone) != 0) {
            continue;
        }
        if (strcmp(status, "active") == 0 && target->status != 0) {
            continue;
        }
        if (strcmp(status, "down") == 0 && target->status != 1) {
            continue;
        }
        if (target->value < min_value) {
            continue;
        }
        matches[count] = target;
        count += 1;
    }
    if (count == 0) {
        snprintf(out, OUT_SIZE, "NONE");
        return;
    }
    qsort(matches, (size_t)count, sizeof(matches[0]), compare_target_id);
    int used = 0;
    out[0] = '\0';
    for (i = 0; i < count; i += 1) {
        const Target *target = matches[i];
        int written = snprintf(out + used, (size_t)(OUT_SIZE - used),
                               "%sT %s %s %d %d %s %d",
                               used > 0 ? "\n" : "",
                               target->id, target->zone, target->difficulty,
                               target->value, status_name(target), target->attempts);
        used += written;
    }
}
