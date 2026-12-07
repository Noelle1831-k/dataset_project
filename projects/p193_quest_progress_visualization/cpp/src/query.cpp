#include "app.hpp"

std::string progress_bar(int percent) {
    int filled = percent / 10;
    if (filled < 0) {
        filled = 0;
    }
    if (filled > 10) {
        filled = 10;
    }
    std::string bar = "[";
    int index = 0;
    while (index < 10) {
        if (index < filled) {
            bar += "#";
        } else {
            bar += ".";
        }
        index += 1;
    }
    bar += "]";
    return bar;
}

std::string format_quest(const Quest &quest) {
    int percent = quest_percent(quest);
    return "Q " + std::to_string(quest.qid) + " "
        + std::to_string(quest.progress) + "/" + std::to_string(quest.target) + " "
        + std::to_string(percent) + " " + std::to_string(quest.reward) + " "
        + std::to_string(quest.priority) + " " + quest_status(quest) + " "
        + progress_bar(percent);
}

bool quest_matches(const Quest &quest, const std::string &mode) {
    if (mode == "all") {
        return true;
    }
    if (mode == "active") {
        return quest.progress < quest.target;
    }
    if (mode == "done") {
        return quest.progress >= quest.target;
    }
    return false;
}

std::vector<Quest> select_quests(const State &state, const std::string &mode) {
    std::vector<Quest> chosen;
    for (const Quest &quest : state.quests) {
        if (quest_matches(quest, mode)) {
            chosen.push_back(quest);
        }
    }
    std::sort(chosen.begin(), chosen.end(), [](const Quest &left, const Quest &right) {
        return left.qid < right.qid;
    });
    return chosen;
}

std::vector<std::string> render_list(const State &state, const std::string &mode) {
    std::vector<std::string> lines;
    std::vector<Quest> chosen = select_quests(state, mode);
    for (const Quest &quest : chosen) {
        lines.push_back(format_quest(quest));
    }
    return lines;
}

std::string render_one(const State &state, int qid) {
    const Quest *quest = get_quest(state, qid);
    if (quest == nullptr) {
        return "ERR NOT_FOUND";
    }
    return format_quest(*quest);
}
