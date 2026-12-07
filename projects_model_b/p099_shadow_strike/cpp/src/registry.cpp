#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::addAgent(const Agent &agent) {
    if (agents_.find(agent.agent_id) != agents_.end()) {
        throw Fault("DUPLICATE");
    }
    if (static_cast<i64>(agents_.size()) >= MAX_AGENTS) {
        throw Fault("LIMIT");
    }
    agents_[agent.agent_id] = agent;
}

void Registry::addTarget(const Target &target) {
    if (targets_.find(target.target_id) != targets_.end()) {
        throw Fault("DUPLICATE");
    }
    if (static_cast<i64>(targets_.size()) >= MAX_TARGETS) {
        throw Fault("LIMIT");
    }
    targets_[target.target_id] = target;
}

Agent &Registry::getAgentMutable(const string &id) {
    auto found = agents_.find(id);
    if (found == agents_.end()) {
        throw Fault("NOT_FOUND");
    }
    return found->second;
}

const Agent &Registry::getAgent(const string &id) const {
    auto found = agents_.find(id);
    if (found == agents_.end()) {
        throw Fault("NOT_FOUND");
    }
    return found->second;
}

Target &Registry::getTargetMutable(const string &id) {
    auto found = targets_.find(id);
    if (found == targets_.end()) {
        throw Fault("NOT_FOUND");
    }
    return found->second;
}

const Target &Registry::getTarget(const string &id) const {
    auto found = targets_.find(id);
    if (found == targets_.end()) {
        throw Fault("NOT_FOUND");
    }
    return found->second;
}

bool Registry::removeAgent(const string &id) {
    return agents_.erase(id) > 0;
}

bool Registry::removeTarget(const string &id) {
    return targets_.erase(id) > 0;
}

i64 Registry::agentCount() const {
    return static_cast<i64>(agents_.size());
}

i64 Registry::targetCount() const {
    return static_cast<i64>(targets_.size());
}

i64 Registry::activeTargets() const {
    i64 total = 0;
    for (const auto &pair : targets_) {
        if (pair.second.active) {
            total += 1;
        }
    }
    return total;
}

i64 Registry::eliminatedTargets() const {
    i64 total = 0;
    for (const auto &pair : targets_) {
        if (!pair.second.active) {
            total += 1;
        }
    }
    return total;
}

i64 Registry::totalScore() const {
    i64 total = 0;
    for (const auto &pair : agents_) {
        total += pair.second.score;
    }
    return total;
}

vector<Agent> Registry::agentList() const {
    vector<Agent> rows;
    for (const auto &pair : agents_) {
        rows.push_back(pair.second);
    }
    return rows;
}

vector<Target> Registry::targetList() const {
    vector<Target> rows;
    for (const auto &pair : targets_) {
        rows.push_back(pair.second);
    }
    return rows;
}
