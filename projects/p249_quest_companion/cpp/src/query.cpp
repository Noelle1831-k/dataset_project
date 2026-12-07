#include "app.hpp"

namespace qc {

std::string questLine(const Quest &quest) {
    int done = 0;
    int total = 0;
    objectiveCounts(quest, done, total);
    return "Q " + std::to_string(quest.id) + " " + quest.category + " " +
           std::to_string(quest.difficulty) + " " + std::to_string(quest.reward) + " " +
           std::to_string(progressBp(quest)) + " " + questStatus(quest) + " " +
           std::to_string(done) + "/" + std::to_string(total) + " " + quest.title;
}

std::vector<Quest *> selectQuests(State &state, const std::string &mode,
                                  const std::string &category) {
    std::vector<Quest *> selected;
    for (Quest *quest : allQuests(state)) {
        std::string status = questStatus(*quest);
        if (mode == "OPEN" && status != "OPEN") {
            continue;
        }
        if (mode == "DONE" && status != "DONE") {
            continue;
        }
        if (mode == "CAT" && quest->category != category) {
            continue;
        }
        selected.push_back(quest);
    }
    return selected;
}

std::vector<std::string> queryList(State &state, const std::string &mode,
                                   const std::string &category) {
    std::vector<Quest *> items = selectQuests(state, mode, category);
    std::vector<std::string> lines;
    lines.push_back("QUESTS " + std::to_string(items.size()));
    for (Quest *quest : items) {
        lines.push_back(questLine(*quest));
    }
    return lines;
}

bool detailLines(State &state, int questId, std::vector<std::string> &lines) {
    Quest *quest = findQuest(state, questId);
    if (quest == nullptr) {
        return false;
    }
    int done = 0;
    int total = 0;
    objectiveCounts(*quest, done, total);
    lines.push_back("DETAIL " + std::to_string(quest->id) + " " + quest->title + " " +
                    quest->category + " " + std::to_string(quest->difficulty) + " " +
                    std::to_string(quest->reward) + " " + std::to_string(progressBp(*quest)) +
                    " " + questStatus(*quest) + " " + std::to_string(done) + "/" +
                    std::to_string(total));
    for (std::size_t i = 0; i < quest->objectives.size(); i += 1) {
        const Objective &objective = quest->objectives[i];
        lines.push_back("O " + std::to_string(i + 1) + " " +
                        std::to_string(objective.weight) + " " +
                        (objective.done ? "1" : "0") + " " + objective.desc);
    }
    return true;
}

std::vector<std::string> categoryNames(State &state) {
    std::vector<std::string> names;
    for (Quest *quest : allQuests(state)) {
        bool found = false;
        for (const std::string &name : names) {
            if (name == quest->category) {
                found = true;
                break;
            }
        }
        if (!found) {
            names.push_back(quest->category);
        }
    }
    return names;
}

}
