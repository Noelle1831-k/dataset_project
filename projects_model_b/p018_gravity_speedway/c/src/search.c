#include "common.h"

static bool srch_matches(const Racer *racer, const char *craft, const char *status) {
    if (craft[0] != '\0' && strcmp(racer->craft, craft) != 0) {
        return false;
    }
    if (status[0] != '\0' && strcmp(racer->status, status) != 0) {
        return false;
    }
    return true;
}

int srch_collect(Registry *registry, const char *craft, const char *status,
                 Racer *out[], int capacity) {
    int count = 0;
    for (int index = 0; index < registry->count && count < capacity; index++) {
        Racer *racer = &registry->racers[index];
        if (srch_matches(racer, craft, status)) {
            out[count] = racer;
            count++;
        }
    }
    return count;
}

static int srch_order(const Racer *left, const Racer *right) {
    if (left->distance != right->distance) {
        return left->distance > right->distance ? -1 : 1;
    }
    if (left->best_gain != right->best_gain) {
        return left->best_gain > right->best_gain ? -1 : 1;
    }
    if (left->runs != right->runs) {
        return left->runs < right->runs ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void srch_rank(Racer *racers[], int count, int limit, Racer *out[]) {
    for (int index = 1; index < count; index++) {
        Racer *current = racers[index];
        int position = index;
        while (position > 0 && srch_order(current, racers[position - 1]) < 0) {
            racers[position] = racers[position - 1];
            position--;
        }
        racers[position] = current;
    }
    int shown = count < limit ? count : limit;
    for (int index = 0; index < shown; index++) {
        out[index] = racers[index];
    }
}

void srch_render(const Racer *racer, char *line, size_t capacity) {
    snprintf(line, capacity,
             "RACER id=%s craft=%s status=%s distance=%" PRId64
             " energy=%" PRId64 " accel=%" PRId64 " handling=%" PRId64,
             racer->id, racer->craft, racer->status, racer->distance,
             racer->energy, racer->accel, racer->handling);
}
