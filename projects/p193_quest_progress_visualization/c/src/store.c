#include "app.h"

void init_state(State *state) {
    state->count = 0;
    state->history_count = 0;
}

void free_state(State *state) {
    history_clear(state);
}

void make_quest(Quest *quest, int qid, int target, int reward, int priority) {
    quest->qid = qid;
    quest->target = target;
    quest->reward = reward;
    quest->priority = priority;
    quest->progress = 0;
}

int quest_percent(const Quest *quest) {
    return quest->progress * 100 / quest->target;
}

const char *quest_status(const Quest *quest) {
    if (quest->progress >= quest->target) {
        return "DONE";
    }
    return "ACTIVE";
}

int find_index(const State *state, int qid) {
    int index = 0;
    while (index < state->count) {
        if (state->quests[index].qid == qid) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Quest *get_quest(State *state, int qid) {
    int index = find_index(state, qid);
    if (index < 0) {
        return NULL;
    }
    return &state->quests[index];
}

const Quest *get_quest_const(const State *state, int qid) {
    int index = find_index(state, qid);
    if (index < 0) {
        return NULL;
    }
    return &state->quests[index];
}

void clamp_progress(Quest *quest) {
    if (quest->progress > quest->target) {
        quest->progress = quest->target;
    }
    if (quest->progress < 0) {
        quest->progress = 0;
    }
}
