#include "app.h"

int list_cars(const State *state, int min_speed, Car *out, int max_out) {
    int count = 0;
    int i = 0;
    while (i < state->car_count) {
        if (state->cars[i].speed < min_speed) {
            i += 1;
            continue;
        }
        if (count >= max_out) {
            break;
        }
        int pos = count;
        while (pos > 0 && strcmp(out[pos - 1].id, state->cars[i].id) > 0) {
            out[pos] = out[pos - 1];
            pos -= 1;
        }
        out[pos] = state->cars[i];
        count += 1;
        i += 1;
    }
    return count;
}

int cars_on_track(const State *state, const char *track,
                  char out[][ID_LIMIT + 1], int max_out) {
    int count = 0;
    int i = 0;
    while (i < state->result_count) {
        if (strcmp(state->results[i].track, track) != 0) {
            i += 1;
            continue;
        }
        int j = 0;
        bool seen = false;
        while (j < count) {
            if (strcmp(out[j], state->results[i].car) == 0) {
                seen = true;
                break;
            }
            j += 1;
        }
        if (!seen && count < max_out) {
            copy_text(out[count], ID_LIMIT + 1, state->results[i].car);
            count += 1;
        }
        i += 1;
    }
    return count;
}

bool fastest_for(const State *state, const char *track, const char *cid, RaceResult *out) {
    bool found = false;
    int i = 0;
    while (i < state->result_count) {
        const RaceResult *res = &state->results[i];
        if (strcmp(res->track, track) == 0 && strcmp(res->car, cid) == 0) {
            if (!found || res->ms < out->ms) {
                *out = *res;
                found = true;
            }
        }
        i += 1;
    }
    return found;
}
