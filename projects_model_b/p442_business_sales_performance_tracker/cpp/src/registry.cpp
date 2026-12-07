#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::Registry::exists(const string& id) const {
    return records.count(id) != 0;
}

Sale* engine::Registry::find(const string& id) {
    auto it = records.find(id);
    return it == records.end() ? nullptr : &it->second;
}

const Sale* engine::Registry::find(const string& id) const {
    auto it = records.find(id);
    return it == records.end() ? nullptr : &it->second;
}

void engine::Registry::put(const Sale& sale) {
    records[sale.id] = sale;
}

bool engine::Registry::erase(const string& id) {
    return records.erase(id) != 0;
}

bool engine::Registry::goal(const string& rep, i64& out) const {
    auto it = goals.find(rep);
    if (it == goals.end()) return false;
    out = it->second;
    return true;
}

void engine::Registry::set_goal(const string& rep, i64 target) {
    goals[rep] = target;
}

vector<Sale> engine::Registry::for_rep(const string& rep) const {
    vector<Sale> result;
    for (const auto& entry : records) {
        if (entry.second.rep == rep) result.push_back(entry.second);
    }
    return result;
}

vector<Sale> engine::Registry::all() const {
    vector<Sale> result;
    for (const auto& entry : records) result.push_back(entry.second);
    return result;
}

State engine::Registry::snapshot() const {
    State state;
    state.records = records;
    state.goals = goals;
    return state;
}

void engine::Registry::restore(const State& state) {
    records = state.records;
    goals = state.goals;
}

Totals engine::Registry::totals() const {
    Totals total{records.size(), 0, 0};
    for (const auto& entry : records) {
        if (entry.second.closed) total.closed += 1;
    }
    total.open = total.total - total.closed;
    return total;
}

bool engine::reg_exists(const Registry& registry, const string& id) {
    return registry.records.find(id) != registry.records.end();
}

Sale* engine::reg_mutable(Registry& registry, const string& id) {
    auto position = registry.records.find(id);
    return position == registry.records.end() ? nullptr : &position->second;
}

void engine::reg_store(Registry& registry, const Sale& sale) {
    registry.records[sale.id] = sale;
}

bool engine::reg_delete(Registry& registry, const string& id) {
    return registry.records.erase(id) != 0;
}

bool engine::reg_target(const Registry& registry, const string& rep, i64& target) {
    auto position = registry.goals.find(rep);
    if (position == registry.goals.end()) return false;
    target = position->second;
    return true;
}

void engine::reg_target_set(Registry& registry, const string& rep, i64 target) {
    registry.goals[rep] = target;
}
