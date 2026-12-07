#include "common.hpp"

using namespace std;

namespace engine {

vector<Node> srch_filter(const Engine &engine, int tier, bool tier_all,
                         const string &state) {
    vector<Node> selected;
    for (const Node &node : engine.registry().ordered()) {
        if (!tier_all && node.tier != tier) {
            continue;
        }
        string current = engine.node_status(node);
        if (state != "all" && current != state) {
            continue;
        }
        selected.push_back(node);
    }
    return selected;
}

vector<Node> srch_top(const Engine &engine, i64 limit) {
    vector<Node> ranked;
    for (const Node &node : engine.registry().nodes()) {
        if (node.ranks > 0) {
            ranked.push_back(node);
        }
    }
    sort(ranked.begin(), ranked.end(), [](const Node &left, const Node &right) {
        i64 left_score = dom_score(left);
        i64 right_score = dom_score(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        if (left.ranks != right.ranks) {
            return left.ranks > right.ranks;
        }
        if (left.tier != right.tier) {
            return left.tier > right.tier;
        }
        return left.id < right.id;
    });
    if (limit < static_cast<i64>(ranked.size())) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

}  // namespace engine
