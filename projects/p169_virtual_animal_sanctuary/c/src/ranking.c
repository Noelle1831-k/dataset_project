#include "app.h"

int wellness(const Animal *animal) {
    int base = animal->health * 4;
    int youth = (40 - animal->age) * 2;
    int nutrition = animal->food;
    if (nutrition > 30) {
        nutrition = 30;
    }
    int habitat = (animal->zone - 'A') * 5;
    return clamp_value(base + youth + nutrition + habitat, 0, 1000);
}

int score_all(const State *state, Ranked *ranked) {
    for (int i = 0; i < state->count; i += 1) {
        ranked[i].score = wellness(&state->animals[i]);
        strcpy(ranked[i].id, state->animals[i].id);
    }
    for (int i = 1; i < state->count; i += 1) {
        Ranked key = ranked[i];
        int j = i - 1;
        while (j >= 0) {
            int before = 0;
            if (ranked[j].score < key.score) {
                before = 1;
            } else if (ranked[j].score == key.score &&
                       strcmp(ranked[j].id, key.id) > 0) {
                before = 1;
            }
            if (!before) {
                break;
            }
            ranked[j + 1] = ranked[j];
            j -= 1;
        }
        ranked[j + 1] = key;
    }
    return state->count;
}

void top(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap) {
    if (ntok != 2) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    int limit = 0;
    if (!parse_range(tokens[1], 1, 50, &limit)) {
        buf_add(out, cap, "ERR RANGE");
        return;
    }
    Ranked ranked[MAX_ANIMALS];
    int total = score_all(state, ranked);
    int taken = limit;
    if (taken > total) {
        taken = total;
    }
    buf_add(out, cap, "TOP ");
    buf_add_int(out, cap, taken);
    int index = 0;
    while (index < taken) {
        buf_add(out, cap, "\n");
        buf_add_int(out, cap, index + 1);
        buf_add(out, cap, " ");
        buf_add(out, cap, ranked[index].id);
        buf_add(out, cap, " ");
        buf_add_int(out, cap, ranked[index].score);
        index += 1;
    }
}
