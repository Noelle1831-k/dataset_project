#include "app.h"

long long total_area(const State *state) {
    long long total = 0;
    int index;
    for (index = 0; index < state->count; index += 1) {
        total += area_of(&state->shapes[index]);
    }
    return total;
}

const char *extremum(const State *state, bool want_max) {
    int best = 0;
    int index;
    if (state->count == 0) {
        return "-";
    }
    for (index = 1; index < state->count; index += 1) {
        long long current = area_of(&state->shapes[index]);
        long long reference = area_of(&state->shapes[best]);
        bool better;
        if (want_max) {
            better = current > reference ||
                     (current == reference &&
                      strcmp(state->shapes[index].id, state->shapes[best].id) < 0);
        } else {
            better = current < reference ||
                     (current == reference &&
                      strcmp(state->shapes[index].id, state->shapes[best].id) < 0);
        }
        if (better) {
            best = index;
        }
    }
    return state->shapes[best].id;
}

int overlap_count(const State *state) {
    int count = 0;
    int first;
    int second;
    for (first = 0; first < state->count; first += 1) {
        for (second = first + 1; second < state->count; second += 1) {
            if (boxes_overlap(&state->shapes[first], &state->shapes[second])) {
                count += 1;
            }
        }
    }
    return count;
}

void format_layer_histogram(const State *state, char *buffer, size_t size) {
    int counts[LAYER_SLOTS];
    size_t used = 0;
    int index;
    memset(counts, 0, sizeof(counts));
    for (index = 0; index < state->count; index += 1) {
        counts[state->shapes[index].layer] += 1;
    }
    buffer[0] = '\0';
    for (index = 0; index < LAYER_SLOTS; index += 1) {
        const char *pattern = (index == 0) ? "%d" : ",%d";
        int written = snprintf(buffer + used, size - used, pattern, counts[index]);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
        if (used >= size) {
            break;
        }
    }
}

void apply_stats(State *state, char tokens[][TOKEN_MAX], int count) {
    char layers[128];
    long long total;
    long long mean = 0;
    (void)tokens;
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    total = total_area(state);
    if (state->count > 0) {
        mean = total / (long long)state->count;
    }
    format_layer_histogram(state, layers, sizeof(layers));
    printf("STAT n=%d area=%lld mean=%lld max=%s min=%s overlaps=%d layers=%s\n",
           state->count, total, mean, extremum(state, true), extremum(state, false),
           overlap_count(state), layers);
}
