#include "app.h"

bool valid_fields(long long target, long long reward, long long priority) {
    return within(target, TARGET_MIN, TARGET_MAX)
        && within(reward, REWARD_MIN, REWARD_MAX)
        && within(priority, PRIORITY_MIN, PRIORITY_MAX);
}

void add_quest(State *state, int qid, int target, int reward, int priority,
               char *output, size_t output_size) {
    if (qid <= 0) {
        snprintf(output, output_size, "ERR RANGE");
        return;
    }
    if (state->count >= MAX_QUESTS) {
        snprintf(output, output_size, "ERR CAPACITY");
        return;
    }
    if (find_index(state, qid) >= 0) {
        snprintf(output, output_size, "ERR EXISTS");
        return;
    }
    if (!valid_fields(target, reward, priority)) {
        snprintf(output, output_size, "ERR RANGE");
        return;
    }
    history_record(state);
    make_quest(&state->quests[state->count], qid, target, reward, priority);
    state->count += 1;
    snprintf(output, output_size, "OK ADD %d", qid);
}

void update_quest(State *state, int qid, int target, int reward, int priority,
                  char *output, size_t output_size) {
    if (!valid_fields(target, reward, priority)) {
        snprintf(output, output_size, "ERR RANGE");
        return;
    }
    Quest *quest = get_quest(state, qid);
    if (quest == NULL) {
        snprintf(output, output_size, "ERR NOT_FOUND");
        return;
    }
    history_record(state);
    quest->target = target;
    quest->reward = reward;
    quest->priority = priority;
    clamp_progress(quest);
    snprintf(output, output_size, "OK UPDATE %d", qid);
}

void apply_act(State *state, int qid, int amount, char *output, size_t output_size) {
    if (amount < 1 || amount > ACT_MAX) {
        snprintf(output, output_size, "ERR RANGE");
        return;
    }
    Quest *quest = get_quest(state, qid);
    if (quest == NULL) {
        snprintf(output, output_size, "ERR NOT_FOUND");
        return;
    }
    if (quest->progress >= quest->target) {
        snprintf(output, output_size, "ERR DONE");
        return;
    }
    history_record(state);
    quest->progress += amount;
    clamp_progress(quest);
    snprintf(output, output_size, "OK ACT %d %d %s", qid, quest->progress,
             quest_status(quest));
}

void remove_quest(State *state, int qid, char *output, size_t output_size) {
    int index = find_index(state, qid);
    if (index < 0) {
        snprintf(output, output_size, "ERR NOT_FOUND");
        return;
    }
    history_record(state);
    int move = index + 1;
    while (move < state->count) {
        state->quests[move - 1] = state->quests[move];
        move += 1;
    }
    state->count -= 1;
    snprintf(output, output_size, "OK REMOVE %d", qid);
}
