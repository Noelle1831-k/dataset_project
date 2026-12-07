#include "app.h"

void state_init(State *state) {
    state->quest_count = 0;
    state->history_count = 0;
}

void state_reset(State *state) {
    state->quest_count = 0;
    state->history_count = 0;
}

Quest *find_quest(State *state, int quest_id) {
    for (int i = 0; i < state->quest_count; i += 1) {
        if (state->quests[i].id == quest_id) {
            return &state->quests[i];
        }
    }
    return NULL;
}

int add_quest(State *state, const Quest *quest) {
    if (state->quest_count >= MAX_QUESTS) {
        return 0;
    }
    state->quests[state->quest_count] = *quest;
    state->quest_count += 1;
    return 1;
}

int remove_quest(State *state, int quest_id) {
    for (int i = 0; i < state->quest_count; i += 1) {
        if (state->quests[i].id == quest_id) {
            for (int j = i; j + 1 < state->quest_count; j += 1) {
                state->quests[j] = state->quests[j + 1];
            }
            state->quest_count -= 1;
            return 1;
        }
    }
    return 0;
}

int add_objective(Quest *quest, int weight, const char *desc) {
    if (quest->objective_count >= MAX_OBJECTIVES) {
        return 0;
    }
    Objective *objective = &quest->objectives[quest->objective_count];
    objective->weight = weight;
    objective->done = 0;
    snprintf(objective->desc, sizeof(objective->desc), "%s", desc);
    quest->objective_count += 1;
    return quest->objective_count;
}

int remove_objective(Quest *quest) {
    if (quest->objective_count <= 0) {
        return 0;
    }
    quest->objective_count -= 1;
    return 1;
}

Objective *find_objective(Quest *quest, int index) {
    if (index < 1 || index > quest->objective_count) {
        return NULL;
    }
    return &quest->objectives[index - 1];
}

int progress_bp(const Quest *quest) {
    long long total = 0;
    long long done = 0;
    for (int i = 0; i < quest->objective_count; i += 1) {
        total += quest->objectives[i].weight;
        if (quest->objectives[i].done) {
            done += quest->objectives[i].weight;
        }
    }
    if (total == 0) {
        return 0;
    }
    return (int)((done * 10000LL) / total);
}

const char *quest_status(const Quest *quest) {
    if (quest->objective_count == 0) {
        return "OPEN";
    }
    for (int i = 0; i < quest->objective_count; i += 1) {
        if (!quest->objectives[i].done) {
            return "OPEN";
        }
    }
    return "DONE";
}

void objective_counts(const Quest *quest, int *done, int *total) {
    int completed = 0;
    for (int i = 0; i < quest->objective_count; i += 1) {
        if (quest->objectives[i].done) {
            completed += 1;
        }
    }
    *done = completed;
    *total = quest->objective_count;
}

int collect_quests(State *state, Quest **items) {
    for (int i = 0; i < state->quest_count; i += 1) {
        items[i] = &state->quests[i];
    }
    return state->quest_count;
}
