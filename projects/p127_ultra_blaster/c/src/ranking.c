#include "app.h"

int threat_of(const Enemy *enemy) {
    return 2 * enemy->hp + enemy->value;
}

void order_enemies(State *state, int *indices, int *count) {
    int alive_idx[MAX_ENEMIES];
    int alive_n = alive_indices(state, alive_idx);
    int total = 0;
    int i = 0;
    while (i < alive_n) {
        int enemy_index = alive_idx[i];
        int pos = total;
        total += 1;
        indices[pos] = enemy_index;
        while (pos > 0) {
            Enemy *candidate = &state->enemies[indices[pos]];
            Enemy *previous = &state->enemies[indices[pos - 1]];
            int candidate_threat = threat_of(candidate);
            int previous_threat = threat_of(previous);
            int swap = 0;
            if (candidate_threat > previous_threat) {
                swap = 1;
            } else if (candidate_threat == previous_threat && strcmp(candidate->id, previous->id) < 0) {
                swap = 1;
            }
            if (!swap) {
                break;
            }
            int hold = indices[pos];
            indices[pos] = indices[pos - 1];
            indices[pos - 1] = hold;
            pos -= 1;
        }
        i += 1;
    }
    *count = total;
}

void op_rank(State *state, const Tokens *args, char *out) {
    if (state->width == 0) {
        fail_text(out, "NO_INIT");
        return;
    }
    if (args->count != 1) {
        fail_text(out, "ARGS");
        return;
    }
    int limit = 0;
    if (!bounded_uint(args->items[0], 0, RANK_MAX, &limit)) {
        fail_text(out, "DOMAIN");
        return;
    }
    int indices[MAX_ENEMIES];
    int ranked = 0;
    order_enemies(state, indices, &ranked);
    int shown = limit;
    if (shown > ranked) {
        shown = ranked;
    }
    append_text(out, "RANK ");
    append_int(out, shown);
    int i = 0;
    while (i < shown) {
        Enemy *enemy = &state->enemies[indices[i]];
        append_text(out, "\nR ");
        append_int(out, i + 1);
        append_text(out, " ");
        append_text(out, enemy->id);
        append_text(out, " ");
        append_int(out, threat_of(enemy));
        i += 1;
    }
}
