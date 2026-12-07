#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool comesFirst(const Quest &left, const Quest &right) {
    if (left.score() != right.score()) {
        return left.score() > right.score();
    }
    return left.qid < right.qid;
}

}  // namespace

vector<Quest> byDifficulty(vector<Quest> quests) {
    sort(quests.begin(), quests.end(), comesFirst);
    return quests;
}

vector<Quest> leaderboard(const Registry &registry, size_t limit) {
    vector<Quest> ranked = byDifficulty(registry.quests());
    if (ranked.size() > limit) {
        ranked.resize(limit);
    }
    return ranked;
}

vector<Quest> filterQuests(const Registry &registry,
                           bool (*predicate)(const Quest &)) {
    vector<Quest> selected;
    for (const Quest &quest : registry.quests()) {
        if (predicate(quest)) {
            selected.push_back(quest);
        }
    }
    return selected;
}

vector<Quest> tierRoster(const Registry &registry, const string &tier) {
    if (find(TIERS.begin(), TIERS.end(), tier) == TIERS.end()) {
        return {};
    }
    vector<Quest> selected;
    for (const Quest &quest : registry.quests()) {
        if (quest.tier() == tier) {
            selected.push_back(quest);
        }
    }
    return byDifficulty(selected);
}

}  // namespace engine
