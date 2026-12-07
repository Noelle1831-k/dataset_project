#include "app.hpp"
#include <algorithm>

namespace qc {

State newState() {
    State state;
    return state;
}

void resetState(State &state) {
    state.quests.clear();
    state.history.clear();
}

Quest *findQuest(State &state, int questId) {
    for (Quest &quest : state.quests) {
        if (quest.id == questId) {
            return &quest;
        }
    }
    return nullptr;
}

void addQuest(State &state, Quest quest) {
    state.quests.push_back(quest);
}

bool removeQuest(State &state, int questId) {
    for (std::size_t i = 0; i < state.quests.size(); i += 1) {
        if (state.quests[i].id == questId) {
            state.quests.erase(state.quests.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

void addObjective(Quest &quest, int weight, const std::string &desc) {
    Objective objective;
    objective.weight = weight;
    objective.done = false;
    objective.desc = desc;
    quest.objectives.push_back(objective);
}

bool removeObjective(Quest &quest) {
    if (quest.objectives.empty()) {
        return false;
    }
    quest.objectives.pop_back();
    return true;
}

Objective *findObjective(Quest &quest, int index) {
    if (index < 1 || index > static_cast<int>(quest.objectives.size())) {
        return nullptr;
    }
    return &quest.objectives[index - 1];
}

int progressBp(const Quest &quest) {
    long long total = 0;
    long long done = 0;
    for (const Objective &objective : quest.objectives) {
        total += objective.weight;
        if (objective.done) {
            done += objective.weight;
        }
    }
    if (total == 0) {
        return 0;
    }
    return static_cast<int>((done * 10000LL) / total);
}

std::string questStatus(const Quest &quest) {
    if (quest.objectives.empty()) {
        return "OPEN";
    }
    for (const Objective &objective : quest.objectives) {
        if (!objective.done) {
            return "OPEN";
        }
    }
    return "DONE";
}

void objectiveCounts(const Quest &quest, int &done, int &total) {
    done = 0;
    for (const Objective &objective : quest.objectives) {
        if (objective.done) {
            done += 1;
        }
    }
    total = static_cast<int>(quest.objectives.size());
}

std::vector<Quest *> allQuests(State &state) {
    std::vector<Quest *> items;
    for (Quest &quest : state.quests) {
        items.push_back(&quest);
    }
    std::sort(items.begin(), items.end(), [](Quest *left, Quest *right) {
        return left->id < right->id;
    });
    return items;
}

std::vector<Quest *> orderedQuests(State &state) {
    return allQuests(state);
}

}
