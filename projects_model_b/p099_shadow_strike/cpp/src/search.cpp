#include "common.hpp"

using namespace std;
using namespace engine;

static void validateFilter(const string &status, const string &sortKey,
                           const vector<string> &sorts) {
    if (status != "all" && status != "active" && status != "eliminated") {
        throw Fault("ARG");
    }
    if (find(sorts.begin(), sorts.end(), sortKey) == sorts.end()) {
        throw Fault("ARG");
    }
}

static void trimToLimit(vector<Agent> &rows, i64 limit) {
    if (static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
}

static void trimTargets(vector<Target> &rows, i64 limit) {
    if (static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
}

vector<Agent> engine::filterAgents(const Registry &registry,
                                   const string &status,
                                   const string &sortKey, i64 limit) {
    validateFilter(status, sortKey, {"id", "score", "skill", "stealth",
                                     "strikes"});
    vector<Agent> rows;
    if (status != "eliminated") {
        rows = registry.agentList();
    }
    sort(rows.begin(), rows.end(), [&](const Agent &left, const Agent &right) {
        i64 delta = 0;
        if (sortKey == "score") {
            delta = right.score - left.score;
        } else if (sortKey == "skill") {
            delta = right.skill - left.skill;
        } else if (sortKey == "stealth") {
            delta = right.stealth - left.stealth;
        } else if (sortKey == "strikes") {
            delta = right.strikes - left.strikes;
        }
        if (delta != 0) {
            return delta < 0;
        }
        return left.agent_id < right.agent_id;
    });
    trimToLimit(rows, limit);
    return rows;
}

vector<Target> engine::filterTargets(const Registry &registry,
                                     const string &status,
                                     const string &sortKey, i64 limit) {
    validateFilter(status, sortKey, {"id", "guard", "value", "status"});
    vector<Target> rows;
    for (const Target &target : registry.targetList()) {
        if (status == "active" && !target.active) {
            continue;
        }
        if (status == "eliminated" && target.active) {
            continue;
        }
        rows.push_back(target);
    }
    sort(rows.begin(), rows.end(), [&](const Target &left, const Target &right) {
        i64 delta = 0;
        if (sortKey == "guard") {
            delta = right.guard - left.guard;
        } else if (sortKey == "value") {
            delta = right.value - left.value;
        } else if (sortKey == "status") {
            delta = (left.active ? 0 : 1) - (right.active ? 0 : 1);
        }
        if (delta != 0) {
            return delta < 0;
        }
        return left.target_id < right.target_id;
    });
    trimTargets(rows, limit);
    return rows;
}

vector<Agent> engine::leaderboard(const Registry &registry, i64 limit) {
    vector<Agent> rows = registry.agentList();
    sort(rows.begin(), rows.end(), [](const Agent &left, const Agent &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.strikes != right.strikes) {
            return left.strikes > right.strikes;
        }
        return left.agent_id < right.agent_id;
    });
    trimToLimit(rows, limit);
    return rows;
}
