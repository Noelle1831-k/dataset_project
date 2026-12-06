#include "app.h"

int average_of(const int *values, int n) {
    if (n == 0) {
        return 0;
    }
    int total = 0;
    int i = 0;
    while (i < n) {
        total += values[i];
        i += 1;
    }
    return total / n;
}

int median_of(const int *values, int n) {
    if (n == 0) {
        return 0;
    }
    int ordered[MAX_ENEMIES];
    int i = 1;
    ordered[0] = values[0];
    while (i < n) {
        int cursor = values[i];
        int pos = i;
        while (pos > 0 && ordered[pos - 1] > cursor) {
            ordered[pos] = ordered[pos - 1];
            pos -= 1;
        }
        ordered[pos] = cursor;
        i += 1;
    }
    int mid = n / 2;
    if (n % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

int total_threat(State *state) {
    int alive_idx[MAX_ENEMIES];
    int alive_n = alive_indices(state, alive_idx);
    int total = 0;
    int i = 0;
    while (i < alive_n) {
        Enemy *enemy = &state->enemies[alive_idx[i]];
        total += 2 * enemy->hp + enemy->value;
        i += 1;
    }
    return total;
}

void stat_line(State *state, char *out) {
    int alive_idx[MAX_ENEMIES];
    int alive_n = alive_indices(state, alive_idx);
    int hps[MAX_ENEMIES];
    int i = 0;
    while (i < alive_n) {
        hps[i] = state->enemies[alive_idx[i]].hp;
        i += 1;
    }
    append_text(out, "STATS tick=");
    append_int(out, state->tick);
    append_text(out, " score=");
    append_int(out, state->score);
    append_text(out, " credits=");
    append_int(out, state->credits);
    append_text(out, " kills=");
    append_int(out, state->kills);
    append_text(out, " hull=");
    append_int(out, state->hull);
    append_text(out, " fuel=");
    append_int(out, state->fuel);
    append_text(out, " level=");
    append_int(out, state->level);
    append_text(out, " alive=");
    append_int(out, alive_n);
    append_text(out, " threat=");
    append_int(out, total_threat(state));
    append_text(out, " avg_hp=");
    append_int(out, average_of(hps, alive_n));
    append_text(out, " med_hp=");
    append_int(out, median_of(hps, alive_n));
    append_text(out, " collisions=");
    append_int(out, state->collisions);
}

void state_line(State *state, char *out) {
    append_text(out, "STATE tick=");
    append_int(out, state->tick);
    append_text(out, " pos=");
    append_int(out, state->px);
    append_text(out, ",");
    append_int(out, state->py);
    append_text(out, " hull=");
    append_int(out, state->hull);
    append_text(out, " fuel=");
    append_int(out, state->fuel);
    append_text(out, " level=");
    append_int(out, state->level);
    append_text(out, " score=");
    append_int(out, state->score);
    append_text(out, " credits=");
    append_int(out, state->credits);
    append_text(out, " kills=");
    append_int(out, state->kills);
    append_text(out, " alive=");
    append_int(out, count_alive(state));
    append_text(out, " collisions=");
    append_int(out, state->collisions);
    append_text(out, " status=");
    append_text(out, state->over ? "DESTROYED" : "ACTIVE");
}

void op_stats(State *state, char *out) {
    if (state->width == 0) {
        fail_text(out, "NO_INIT");
        return;
    }
    stat_line(state, out);
}

void op_state(State *state, char *out) {
    if (state->width == 0) {
        fail_text(out, "NO_INIT");
        return;
    }
    state_line(state, out);
}
