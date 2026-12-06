#include "app.h"

void init_state(State *state) {
    memset(state, 0, sizeof(State));
}

Goal *find_goal(State *state, int gid) {
    int index;
    for (index = 0; index < state->goal_count; index++) {
        if (state->goals[index].id == gid) {
            return &state->goals[index];
        }
    }
    return NULL;
}

Session *find_session(State *state, int sid) {
    int index;
    for (index = 0; index < state->session_count; index++) {
        if (state->sessions[index].id == sid) {
            return &state->sessions[index];
        }
    }
    return NULL;
}

Word *find_word(State *state, int wid) {
    int index;
    for (index = 0; index < state->word_count; index++) {
        if (state->words[index].id == wid) {
            return &state->words[index];
        }
    }
    return NULL;
}

int add_goal(State *state, int gid, int target) {
    Goal *goal = find_goal(state, gid);
    if (goal != NULL) {
        goal->target = target;
        return 1;
    }
    if (state->goal_count >= GOAL_MAX) {
        return 0;
    }
    state->goals[state->goal_count].id = gid;
    state->goals[state->goal_count].target = target;
    state->goal_count++;
    return 1;
}

int add_session(State *state, int sid, int gid, int minutes, int day) {
    if (find_session(state, sid) != NULL || state->session_count >= SESSION_MAX) {
        return 0;
    }
    state->sessions[state->session_count].id = sid;
    state->sessions[state->session_count].gid = gid;
    state->sessions[state->session_count].minutes = minutes;
    state->sessions[state->session_count].day = day;
    state->session_count++;
    return 1;
}

int upsert_word(State *state, int wid, int gid, const char *term, int mastery) {
    Word *word = find_word(state, wid);
    if (word != NULL) {
        word->gid = gid;
        word->mastery = mastery;
        strncpy(word->term, term, 32);
        word->term[32] = '\0';
        return 1;
    }
    if (state->word_count >= WORD_MAX) {
        return 0;
    }
    word = &state->words[state->word_count];
    word->id = wid;
    word->gid = gid;
    word->mastery = mastery;
    strncpy(word->term, term, 32);
    word->term[32] = '\0';
    state->word_count++;
    return 1;
}
