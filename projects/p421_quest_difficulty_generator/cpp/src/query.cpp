#include "app.hpp"

#include <algorithm>

std::string format_quest(const Quest &quest) {
    int score = quest_score(quest);
    return "QUEST " + quest.qid + " " + std::to_string(quest.tier) + " " +
           std::to_string(quest.enemy) + " " + std::to_string(quest.skill) + " " +
           std::to_string(quest.time) + " " + std::to_string(score) + " " + grade_for(score);
}

bool query_one(Store &store, const std::vector<std::string> &args, std::string &message,
               std::string &error) {
    const std::string &qid = args[0];
    if (!valid_id(qid)) {
        error = "ARG";
        return false;
    }
    Quest *quest = store.get(qid);
    if (quest == NULL) {
        error = "NOT_FOUND";
        return false;
    }
    message = "OK " + format_quest(*quest);
    error.clear();
    return true;
}

static bool quest_id_less(const Quest &left, const Quest &right) {
    return left.qid < right.qid;
}

bool list_quests(Store &store, const std::vector<std::string> &args, std::string &message,
                 std::string &error) {
    int tier = 0;
    if (!parse_tier_spec(args[0], tier, error)) {
        return false;
    }
    std::vector<Quest> selected;
    std::vector<Quest> quests = store.values();
    for (size_t i = 0; i < quests.size(); i += 1) {
        if (tier == 0 || quests[i].tier == tier) {
            selected.push_back(quests[i]);
        }
    }
    std::sort(selected.begin(), selected.end(), quest_id_less);
    std::string output = "OK LIST " + std::to_string(static_cast<int>(selected.size()));
    for (size_t i = 0; i < selected.size(); i += 1) {
        output += "\n" + format_quest(selected[i]);
    }
    message = output;
    error.clear();
    return true;
}
