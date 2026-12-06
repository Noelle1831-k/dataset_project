#include "app.h"

int target_priority(const Target *target) {
    return (target->value * 1000) / (target->difficulty + 10);
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Target *left = *(const Target *const *)left_ptr;
    const Target *right = *(const Target *const *)right_ptr;
    int left_priority = target_priority(left);
    int right_priority = target_priority(right);
    if (left_priority != right_priority) {
        return left_priority > right_priority ? -1 : 1;
    }
    if (left->value != right->value) {
        return left->value > right->value ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void run_rank(const GameState *state, int limit, char *out) {
    const Target *active[MAX_TARGETS];
    int count = 0;
    int i = 0;
    while (i < state->target_count) {
        if (state->targets[i].status == 0) {
            active[count] = &state->targets[i];
            count += 1;
        }
        i += 1;
    }
    if (count == 0) {
        snprintf(out, OUT_SIZE, "NONE");
        return;
    }
    qsort(active, (size_t)count, sizeof(active[0]), compare_rank);
    int selected = limit < count ? limit : count;
    int used = 0;
    out[0] = '\0';
    for (i = 0; i < selected; i += 1) {
        const Target *target = active[i];
        int written = snprintf(out + used, (size_t)(OUT_SIZE - used),
                               "%sR %d %s %d", used > 0 ? "\n" : "",
                               i + 1, target->id, target_priority(target));
        used += written;
    }
}
