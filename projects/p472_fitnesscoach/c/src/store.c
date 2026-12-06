#include "app.h"

Exercise *find_ex(AppState *state, const char *eid) {
    for (int i = 0; i < state->exercise_count; ++i) {
        if (strcmp(state->exercises[i].eid, eid) == 0) {
            return &state->exercises[i];
        }
    }
    return NULL;
}

User *find_user(AppState *state, const char *uid) {
    for (int i = 0; i < state->user_count; ++i) {
        if (strcmp(state->users[i].uid, uid) == 0) {
            return &state->users[i];
        }
    }
    return NULL;
}

bool has_equip(const User *user, const char *equip) {
    if (strcmp(equip, "none") == 0) {
        return true;
    }
    int slot = equip_index(equip);
    if (slot < 0) {
        return false;
    }
    return (user->equip_mask & (1 << slot)) != 0;
}

void remove_ex(AppState *state, const char *eid) {
    for (int i = 0; i < state->exercise_count; ++i) {
        if (strcmp(state->exercises[i].eid, eid) == 0) {
            for (int j = i; j + 1 < state->exercise_count; ++j) {
                state->exercises[j] = state->exercises[j + 1];
            }
            state->exercise_count -= 1;
            return;
        }
    }
}
