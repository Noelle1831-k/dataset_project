#include "app.hpp"

Quest make_quest(int qid, int target, int reward, int priority) {
    Quest quest;
    quest.qid = qid;
    quest.target = target;
    quest.reward = reward;
    quest.priority = priority;
    quest.progress = 0;
    return quest;
}

int quest_percent(const Quest &quest) {
    return quest.progress * 100 / quest.target;
}

const char *quest_status(const Quest &quest) {
    if (quest.progress >= quest.target) {
        return "DONE";
    }
    return "ACTIVE";
}

int find_index(const State &state, int qid) {
    for (std::size_t i = 0; i < state.quests.size(); i += 1) {
        if (state.quests[i].qid == qid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Quest *get_quest(State &state, int qid) {
    int index = find_index(state, qid);
    if (index < 0) {
        return nullptr;
    }
    return &state.quests[static_cast<std::size_t>(index)];
}

const Quest *get_quest(const State &state, int qid) {
    int index = find_index(state, qid);
    if (index < 0) {
        return nullptr;
    }
    return &state.quests[static_cast<std::size_t>(index)];
}

void clamp_progress(Quest &quest) {
    if (quest.progress > quest.target) {
        quest.progress = quest.target;
    }
    if (quest.progress < 0) {
        quest.progress = 0;
    }
}
