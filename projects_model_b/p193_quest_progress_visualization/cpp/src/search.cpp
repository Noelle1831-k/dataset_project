#include "common.hpp"
using namespace std;
using namespace engine;

static i64 primary_value(const Quest& quest, const string& sort_key) {
    if (sort_key == "reward") return quest.reward;
    if (sort_key == "progress") return quest.percent_bps();
    return 0;
}

vector<Quest> engine::sort_quests(vector<Quest> quests, const string& sort_key,
                                  const string& direction) {
    std::sort(quests.begin(), quests.end(), [&](const Quest& left, const Quest& right) {
        if (sort_key == "id") {
            return direction == "desc" ? left.id > right.id : left.id < right.id;
        }
        i64 left_value = primary_value(left, sort_key);
        i64 right_value = primary_value(right, sort_key);
        if (left_value != right_value) {
            return direction == "desc" ? left_value > right_value : left_value < right_value;
        }
        return left.id < right.id;
    });
    return quests;
}

static bool matches(const Quest& quest, const FilterSpec& spec) {
    if (spec.has_status && quest.status != status_value(spec.status)) return false;
    return quest.reward >= spec.min_reward && quest.reward <= spec.max_reward;
}

vector<string> engine::filter_quests(const vector<Quest>& quests, const FilterSpec& spec) {
    vector<Quest> selected;
    for (const Quest& quest : quests) {
        if (matches(quest, spec)) selected.push_back(quest);
    }
    selected = sort_quests(std::move(selected), spec.sort_key, spec.direction);
    size_t shown_count = std::min(selected.size(), static_cast<size_t>(spec.limit));
    vector<string> lines;
    lines.push_back("FILTER matched=" + to_string(selected.size()) +
                    " count=" + to_string(shown_count));
    for (size_t index = 0; index < shown_count; ++index) {
        lines.push_back("Q " + selected[index].snapshot_row());
    }
    return lines;
}

vector<string> engine::build_leaderboard(const vector<Quest>& quests, i64 count) {
    vector<Quest> ranked = quests;
    std::sort(ranked.begin(), ranked.end(), [](const Quest& left, const Quest& right) {
        if (left.reward != right.reward) return left.reward > right.reward;
        return left.id < right.id;
    });
    size_t shown_count = std::min(ranked.size(), static_cast<size_t>(count));
    vector<string> lines;
    lines.push_back("LEADERBOARD count=" + to_string(shown_count));
    for (size_t index = 0; index < shown_count; ++index) {
        const Quest& quest = ranked[index];
        lines.push_back("RANK " + to_string(index + 1) + " id=" + quest.id +
                        " reward=" + to_string(quest.reward) +
                        " percent=" + to_string(quest.percent_bps()));
    }
    return lines;
}
