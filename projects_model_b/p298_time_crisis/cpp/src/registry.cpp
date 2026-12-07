#include "common.hpp"

namespace engine {
using namespace std;

bool Registry::contains(i64 id) const {
    return agents_.count(id) != 0;
}

Agent *Registry::get(i64 id) {
    const auto found = agents_.find(id);
    return found == agents_.end() ? nullptr : &found->second;
}

const Agent *Registry::get(i64 id) const {
    const auto found = agents_.find(id);
    return found == agents_.end() ? nullptr : &found->second;
}

bool Registry::add(const Agent &agent) {
    if (agents_.count(agent.id)) return false;
    if (static_cast<i64>(agents_.size()) >= MAX_AGENTS) throw CliError("CAPACITY");
    agents_.emplace(agent.id, agent);
    order_.push_back(agent.id);
    return true;
}

vector<Agent> Registry::values() const {
    vector<Agent> result;
    result.reserve(order_.size());
    for (const i64 id : order_) {
        const auto found = agents_.find(id);
        if (found != agents_.end()) result.push_back(found->second);
    }
    return result;
}

vector<Agent> Registry::snapshot() const {
    return values();
}

void Registry::restore(const vector<Agent> &snapshot) {
    agents_.clear();
    order_.clear();
    for (const Agent &agent : snapshot) {
        agents_.emplace(agent.id, agent);
        order_.push_back(agent.id);
    }
}

size_t Registry::size() const {
    return agents_.size();
}

unordered_map<string, i64> Registry::status_counts() const {
    unordered_map<string, i64> counts{{"active", 0}, {"alert", 0}, {"critical", 0}};
    for (const Agent &agent : values()) counts[agent.status] += 1;
    return counts;
}
} // namespace engine
