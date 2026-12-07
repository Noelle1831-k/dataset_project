#include "app.hpp"

bool quest_rank_less(const Quest &left, const Quest &right) {
    int left_pct = quest_percent(left);
    int right_pct = quest_percent(right);
    if (left_pct != right_pct) {
        return left_pct > right_pct;
    }
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    return left.qid < right.qid;
}

std::vector<Quest> ordered_quests(const State &state) {
    std::vector<Quest> ordered = state.quests;
    std::sort(ordered.begin(), ordered.end(), quest_rank_less);
    return ordered;
}

const Quest *best_quest(const State &state) {
    const Quest *best = nullptr;
    for (const Quest &quest : state.quests) {
        if (best == nullptr || quest_rank_less(quest, *best)) {
            best = &quest;
        }
    }
    return best;
}

std::vector<Quest> top_quests(const State &state, int limit) {
    std::vector<Quest> ordered = ordered_quests(state);
    if (limit < static_cast<int>(ordered.size())) {
        ordered.resize(static_cast<std::size_t>(limit));
    }
    return ordered;
}

std::vector<std::string> render_rank(const State &state, int limit) {
    std::vector<std::string> lines;
    std::vector<Quest> order = top_quests(state, limit);
    for (std::size_t i = 0; i < order.size(); i += 1) {
        const Quest &quest = order[i];
        lines.push_back("R " + std::to_string(i + 1) + " " + std::to_string(quest.qid)
            + " " + std::to_string(quest_percent(quest)) + " "
            + std::to_string(quest.priority) + " " + quest_status(quest));
    }
    return lines;
}
