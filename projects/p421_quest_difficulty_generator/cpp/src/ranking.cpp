#include "app.hpp"

#include <algorithm>

int calculate_score(int tier, int enemy, int skill, int time) {
    int base = tier * 40;
    int power = enemy * 3;
    int craft = skill * 2;
    int urgency = 300 - time;
    return base + power + craft + urgency;
}

std::string grade_for(int score) {
    if (score < 1000) {
        return "Easy";
    }
    if (score < 1800) {
        return "Normal";
    }
    if (score < 2600) {
        return "Hard";
    }
    return "Epic";
}

int quest_score(const Quest &quest) {
    return calculate_score(quest.tier, quest.enemy, quest.skill, quest.time);
}

std::vector<Quest> sort_for_ranking(std::vector<Quest> quests) {
    std::sort(quests.begin(), quests.end(), [](const Quest &left, const Quest &right) {
        int left_score = quest_score(left);
        int right_score = quest_score(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.qid < right.qid;
    });
    return quests;
}

std::vector<Quest> top_k(std::vector<Quest> quests, int limit) {
    std::vector<Quest> ordered = sort_for_ranking(quests);
    if (static_cast<int>(ordered.size()) > limit) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

std::string rank_lines(const std::vector<Quest> &quests, int limit) {
    std::vector<Quest> ordered = top_k(quests, limit);
    std::string output = "OK TOP " + std::to_string(static_cast<int>(ordered.size()));
    for (size_t i = 0; i < ordered.size(); i += 1) {
        int score = quest_score(ordered[i]);
        int position = static_cast<int>(i) + 1;
        output += "\nRANK " + std::to_string(position) + " " + ordered[i].qid + " " +
                  std::to_string(score) + " " + grade_for(score);
    }
    return output;
}
