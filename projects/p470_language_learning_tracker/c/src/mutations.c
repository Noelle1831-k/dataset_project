#include "app.h"

const char *set_goal(State *state, History *history, int gid, int target) {
    if (find_goal(state, gid) == NULL && state->goal_count >= GOAL_MAX) {
        return "FULL";
    }
    remember(history, state, "GOAL");
    add_goal(state, gid, target);
    return NULL;
}

const char *create_session(State *state, History *history, int sid, int gid, int minutes, int day) {
    if (find_session(state, sid) != NULL) {
        return "DUP_ID";
    }
    remember(history, state, "SESSION");
    if (!add_session(state, sid, gid, minutes, day)) {
        history->count--;
        return "FULL";
    }
    return NULL;
}

const char *put_word(State *state, History *history, int wid, int gid, const char *term, int mastery) {
    if (find_word(state, wid) == NULL && state->word_count >= WORD_MAX) {
        return "FULL";
    }
    remember(history, state, "WORD");
    if (!upsert_word(state, wid, gid, term, mastery)) {
        history->count--;
        return "FULL";
    }
    return NULL;
}

const char *remove_goal(State *state, History *history, int gid) {
    int index;
    int out = 0;
    if (find_goal(state, gid) == NULL) {
        return "NO_GOAL";
    }
    remember(history, state, "DROP_G");
    for (index = 0; index < state->goal_count; index++) {
        if (state->goals[index].id != gid) {
            state->goals[out] = state->goals[index];
            out++;
        }
    }
    state->goal_count = out;
    out = 0;
    for (index = 0; index < state->session_count; index++) {
        if (state->sessions[index].gid != gid) {
            state->sessions[out] = state->sessions[index];
            out++;
        }
    }
    state->session_count = out;
    out = 0;
    for (index = 0; index < state->word_count; index++) {
        if (state->words[index].gid != gid) {
            state->words[out] = state->words[index];
            out++;
        }
    }
    state->word_count = out;
    return NULL;
}

const char *remove_session(State *state, History *history, int sid) {
    int index;
    int out = 0;
    if (find_session(state, sid) == NULL) {
        return "NO_SESSION";
    }
    remember(history, state, "DROP_S");
    for (index = 0; index < state->session_count; index++) {
        if (state->sessions[index].id != sid) {
            state->sessions[out] = state->sessions[index];
            out++;
        }
    }
    state->session_count = out;
    return NULL;
}

const char *remove_word(State *state, History *history, int wid) {
    int index;
    int out = 0;
    if (find_word(state, wid) == NULL) {
        return "NO_WORD";
    }
    remember(history, state, "DROP_W");
    for (index = 0; index < state->word_count; index++) {
        if (state->words[index].id != wid) {
            state->words[out] = state->words[index];
            out++;
        }
    }
    state->word_count = out;
    return NULL;
}
