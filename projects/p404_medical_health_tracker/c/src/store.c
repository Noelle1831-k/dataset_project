#include "app.h"

void state_init(State *state) {
    state->count = 0;
    state->history_count = 0;
}

int state_find(const State *state, long long id) {
    int index = 0;
    for (index = 0; index < state->count; ++index) {
        if (state->records[index].id == id) {
            return index;
        }
    }
    return -1;
}

int state_size(const State *state) {
    return state->count;
}

bool state_put(State *state, const Record *record) {
    if (state->count >= MAX_RECORDS) {
        return false;
    }
    state->records[state->count] = *record;
    state->count += 1;
    return true;
}

bool state_remove(State *state, long long id) {
    int index = state_find(state, id);
    if (index < 0) {
        return false;
    }
    state->count -= 1;
    if (index != state->count) {
        state->records[index] = state->records[state->count];
    }
    return true;
}

int state_snapshot(const State *state, Record *out) {
    int index = 0;
    for (index = 0; index < state->count; ++index) {
        out[index] = state->records[index];
    }
    return state->count;
}

int record_score(const Record *record) {
    long long step_points = 0;
    long long sleep_points = 0;
    long long calorie_points = 0;
    long long stress_points = 0;
    long long capped_steps = record->steps;
    if (capped_steps > 10000LL) {
        capped_steps = 10000LL;
    }
    step_points = capped_steps * 30LL / 10000LL;
    if (record->sleep <= 480LL) {
        sleep_points = record->sleep * 30LL / 480LL;
    } else {
        sleep_points = 30LL - (record->sleep - 480LL) * 30LL / 480LL;
        if (sleep_points < 0LL) {
            sleep_points = 0LL;
        }
    }
    if (record->calories <= 2000LL) {
        calorie_points = record->calories * 20LL / 2000LL;
    } else {
        calorie_points = 20LL -
                         (record->calories - 2000LL) * 20LL / 2000LL;
        if (calorie_points < 0LL) {
            calorie_points = 0LL;
        }
    }
    stress_points = (10LL - record->stress) * 20LL / 9LL;
    return (int)(step_points + sleep_points +
                 calorie_points + stress_points);
}

long long record_field(const Record *record, int field) {
    if (field == FIELD_STEPS) {
        return record->steps;
    }
    if (field == FIELD_SLEEP) {
        return record->sleep;
    }
    if (field == FIELD_CALORIES) {
        return record->calories;
    }
    return record->stress;
}

void record_set(Record *record, int field, long long value) {
    if (field == FIELD_STEPS) {
        record->steps = value;
    } else if (field == FIELD_SLEEP) {
        record->sleep = value;
    } else if (field == FIELD_CALORIES) {
        record->calories = value;
    } else {
        record->stress = value;
    }
}
