#include "common.hpp"

using namespace std;

namespace engine {

vector<const Node*> rankNodes(const Registry& registry, i64 k) {
    vector<const Node*> nodes;
    nodes.reserve(registry.nodes.size());
    for (const auto& entry : registry.nodes) nodes.push_back(&entry.second);
    sort(nodes.begin(), nodes.end(), [](const Node* left, const Node* right) {
        i64 inLeft = static_cast<i64>(left->in.size());
        i64 inRight = static_cast<i64>(right->in.size());
        if (inLeft != inRight) return inLeft > inRight;
        if (left->loc != right->loc) return left->loc > right->loc;
        return left->name < right->name;
    });
    i64 wanted = k;
    if (wanted < 0) wanted = 0;
    if (wanted > static_cast<i64>(nodes.size())) wanted = static_cast<i64>(nodes.size());
    nodes.resize(static_cast<size_t>(wanted));
    return nodes;
}

vector<string> impactSet(const Registry& registry, const string& name) {
    set<string> seen;
    vector<string> queue{name};
    size_t head = 0;
    while (head < queue.size()) {
        const Node* node = registry.get(queue[head]);
        head += 1;
        if (node == nullptr) continue;
        for (const string& src : node->in) {
            if (src == name) continue;
            if (seen.insert(src).second) queue.push_back(src);
        }
    }
    return vector<string>(seen.begin(), seen.end());
}

vector<string> scanByLoc(const Registry& registry, i64 lo, i64 hi) {
    vector<string> hits;
    for (const auto& entry : registry.nodes) {
        if (entry.second.loc >= lo && entry.second.loc <= hi) {
            hits.push_back(entry.first);
        }
    }
    return hits;
}

vector<string> filterDegree(const Registry& registry, i64 minDegree) {
    vector<string> hits;
    for (const auto& entry : registry.nodes) {
        i64 degree = static_cast<i64>(entry.second.out.size() + entry.second.in.size());
        if (degree >= minDegree) hits.push_back(entry.first);
    }
    return hits;
}

Result leaderboardLines(const Registry& registry, i64 k) {
    if (registry.isEmpty()) {
        return Result{false, {renderErr({"EMPTY", "LEADERBOARD", to_string(k)})}};
    }
    vector<string> lines{renderOk({"LEADERBOARD", to_string(k)})};
    vector<const Node*> ranked = rankNodes(registry, k);
    i64 rank = 1;
    for (const Node* node : ranked) {
        lines.push_back(to_string(rank) + " " + node->name +
                        " in=" + to_string(node->in.size()) +
                        " out=" + to_string(node->out.size()) +
                        " loc=" + to_string(node->loc));
        rank += 1;
    }
    return Result{true, lines};
}

Result impactLines(const Registry& registry, const string& name) {
    const Node* node = registry.get(name);
    if (node == nullptr) {
        return Result{false, {renderErr({"NOENT", "IMPACT", name})}};
    }
    vector<string> deps = impactSet(registry, name);
    string head = "IMPACT " + name + " dependents=" + to_string(deps.size()) +
                  " direct=" + to_string(node->in.size()) +
                  " fanout=" + to_string(node->out.size());
    string tail = "DEPENDENTS ";
    if (deps.empty()) {
        tail += "-";
    } else {
        for (size_t i = 0; i < deps.size(); i += 1) {
            if (i > 0) tail += ",";
            tail += deps[i];
        }
    }
    return Result{true, {renderHead(head), tail}};
}

}  // namespace engine
