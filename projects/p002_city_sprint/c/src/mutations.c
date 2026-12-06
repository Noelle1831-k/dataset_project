#include "app.h"

typedef struct {
    int rid;
    int progress;
    int finished;
} Before;

static int before_progress(const Before *before, int count, int rid) {
    for (int index = 0; index < count; index += 1) {
        if (before[index].rid == rid) {
            return before[index].progress;
        }
    }
    return 0;
}

static int draft_bonus(const Racer *racer, const Before *before, int count) {
    for (int index = 0; index < count; index += 1) {
        if (before[index].rid == racer->rid || before[index].finished) {
            continue;
        }
        int gap = before[index].progress - before_progress(before, count, racer->rid);
        if (gap > 0 && gap <= 120) {
            return 10;
        }
    }
    return 0;
}

const char *mutations_add_racer(RaceState *state, int rid, const char *name,
                                int speed, int handling, int stamina) {
    if (!state->initialized) {
        return "STATE";
    }
    if (state->racer_count >= state->capacity) {
        return "FULL";
    }
    if (store_find_racer(state, rid) != NULL) {
        return "DUP";
    }
    Racer racer;
    memset(&racer, 0, sizeof(racer));
    racer.rid = rid;
    strncpy(racer.name, name, MAX_NAME_LEN);
    racer.name[MAX_NAME_LEN] = '\0';
    racer.speed = speed;
    racer.handling = handling;
    racer.stamina = stamina;
    racer.progress = 0;
    racer.finished = false;
    racer.finish_tick = 0;
    store_add_racer(state, &racer);
    return NULL;
}

const char *mutations_delete_racer(RaceState *state, int rid) {
    if (!state->initialized) {
        return "STATE";
    }
    if (!store_remove_racer(state, rid)) {
        return "NOTFOUND";
    }
    return NULL;
}

const char *mutations_step_race(RaceState *state, int ticks) {
    if (!state->initialized) {
        return "STATE";
    }
    if (ticks < 1 || ticks > 200) {
        return "ARG";
    }
    for (int tick = 0; tick < ticks; tick += 1) {
        Before before[MAX_CAPACITY];
        int before_count = 0;
        for (int index = 0; index < state->racer_count; index += 1) {
            before[index].rid = state->racers[index].rid;
            before[index].progress = state->racers[index].progress;
            before[index].finished = state->racers[index].finished ? 1 : 0;
            before_count += 1;
        }
        int absolute_tick = state->elapsed + 1;
        for (int index = 0; index < state->racer_count; index += 1) {
            Racer *racer = &state->racers[index];
            if (racer->finished) {
                continue;
            }
            int bonus = draft_bonus(racer, before, before_count);
            int penalty = 0;
            if ((absolute_tick + racer->rid) % 5 == 0) {
                penalty = 40 - racer->handling * 3;
                if (penalty < 0) {
                    penalty = 0;
                }
            }
            int gain = racer->speed + racer->stamina / 20 - penalty + bonus;
            if (gain < 1) {
                gain = 1;
            }
            racer->progress += gain;
            if (racer->stamina > 0) {
                racer->stamina -= 1;
            }
            if (racer->progress >= TRACK_LEN && !racer->finished) {
                racer->finished = true;
                racer->finish_tick = absolute_tick;
            }
        }
        state->elapsed += 1;
    }
    return NULL;
}
