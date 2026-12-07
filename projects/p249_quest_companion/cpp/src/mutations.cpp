#include "app.hpp"

namespace qc {

std::string createQuest(State &state, int questId, const std::string &title,
                        const std::string &category, int difficulty, int reward) {
    if (findQuest(state, questId) != nullptr) {
        return "DUP_ID";
    }
    if (static_cast<int>(state.quests.size()) >= MAX_QUESTS) {
        return "CAP";
    }
    Quest quest;
    quest.id = questId;
    quest.title = title;
    quest.category = category;
    quest.difficulty = difficulty;
    quest.reward = reward;
    addQuest(state, quest);
    recordAction(state, "QUEST", questId);
    return "";
}

std::string attachObjective(State &state, int questId, int weight, const std::string &desc) {
    Quest *quest = findQuest(state, questId);
    if (quest == nullptr) {
        return "NO_QUEST";
    }
    if (static_cast<int>(quest->objectives.size()) >= MAX_OBJECTIVES) {
        return "CAP";
    }
    addObjective(*quest, weight, desc);
    recordAction(state, "OBJ", questId);
    return "";
}

std::string completeObjective(State &state, int questId, int index) {
    Quest *quest = findQuest(state, questId);
    if (quest == nullptr) {
        return "NO_QUEST";
    }
    if (index < 1 || index > static_cast<int>(quest->objectives.size())) {
        return "INDEX";
    }
    Objective *objective = findObjective(*quest, index);
    if (objective->done) {
        return "DONE";
    }
    objective->done = true;
    recordAction(state, "DO", questId, index);
    return "";
}

void mutationResult(State &state, int questId, int &progress, std::string &status) {
    Quest *quest = findQuest(state, questId);
    progress = progressBp(*quest);
    status = questStatus(*quest);
}

}
