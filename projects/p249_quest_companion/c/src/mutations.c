#include "app.h"

const char *create_quest(State *state, int quest_id, const char *title,
                         const char *category, int difficulty, int reward) {
    if (find_quest(state, quest_id) != NULL) {
        return "DUP_ID";
    }
    if (state->quest_count >= MAX_QUESTS) {
        return "CAP";
    }
    Quest quest;
    memset(&quest, 0, sizeof(quest));
    quest.id = quest_id;
    snprintf(quest.title, sizeof(quest.title), "%s", title);
    snprintf(quest.category, sizeof(quest.category), "%s", category);
    quest.difficulty = difficulty;
    quest.reward = reward;
    if (!add_quest(state, &quest)) {
        return "CAP";
    }
    record_action(state, "QUEST", quest_id, 0);
    return NULL;
}

const char *attach_objective(State *state, int quest_id, int weight, const char *desc) {
    Quest *quest = find_quest(state, quest_id);
    if (quest == NULL) {
        return "NO_QUEST";
    }
    if (quest->objective_count >= MAX_OBJECTIVES) {
        return "CAP";
    }
    add_objective(quest, weight, desc);
    record_action(state, "OBJ", quest_id, 0);
    return NULL;
}

const char *complete_objective(State *state, int quest_id, int index) {
    Quest *quest = find_quest(state, quest_id);
    if (quest == NULL) {
        return "NO_QUEST";
    }
    if (index < 1 || index > quest->objective_count) {
        return "INDEX";
    }
    Objective *objective = find_objective(quest, index);
    if (objective->done) {
        return "DONE";
    }
    objective->done = 1;
    record_action(state, "DO", quest_id, index);
    return NULL;
}

void mutation_result(State *state, int quest_id, int *progress, const char **status) {
    Quest *quest = find_quest(state, quest_id);
    if (quest == NULL) {
        *progress = 0;
        *status = "OPEN";
        return;
    }
    *progress = progress_bp(quest);
    *status = quest_status(quest);
}
