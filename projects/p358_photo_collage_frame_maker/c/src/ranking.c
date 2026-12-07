#include "app.h"

static bool better(const Placement *candidate, const Placement *current) {
    int area_a = area_of(candidate);
    int area_b = area_of(current);
    if (area_a != area_b) {
        return area_a > area_b;
    }
    return candidate->pid < current->pid;
}

bool cmd_rank(const State *state, char *args[], int argc, const char **err) {
    int vals[1];
    *err = NULL;
    if (!int_args(args, argc, 1, vals)) {
        *err = "E_ARGS";
        return false;
    }
    int limit = vals[0];
    if (limit < 1 || limit > 1000) {
        *err = "E_RANGE";
        return false;
    }
    if (!state_has_canvas(state)) {
        *err = "E_NO_CANVAS";
        return false;
    }
    Placement remaining[MAX_PLACEMENTS];
    Placement chosen[MAX_PLACEMENTS];
    int remain_count = state->place_count;
    int chosen_count = 0;
    int i;
    for (i = 0; i < remain_count; i++) {
        remaining[i] = state->places[i];
    }
    while (remain_count > 0 && chosen_count < limit) {
        int best = 0;
        for (i = 1; i < remain_count; i++) {
            if (better(&remaining[i], &remaining[best])) {
                best = i;
            }
        }
        chosen[chosen_count] = remaining[best];
        chosen_count++;
        for (i = best; i + 1 < remain_count; i++) {
            remaining[i] = remaining[i + 1];
        }
        remain_count--;
    }
    printf("RANK %d\n", chosen_count);
    for (i = 0; i < chosen_count; i++) {
        printf("R %d %d\n", chosen[i].pid, area_of(&chosen[i]));
    }
    return true;
}
