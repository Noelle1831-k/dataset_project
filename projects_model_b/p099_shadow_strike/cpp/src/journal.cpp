#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    entries_.clear();
}

size_t Journal::depth() const {
    return entries_.size();
}

void Journal::recordDeploy(const string &kind, const string &entityId) {
    if (entries_.size() >= capacity_) {
        entries_.pop_front();
    }
    JournalEntry entry;
    entry.kind = kind;
    entry.first_id = entityId;
    entries_.push_back(entry);
}

void Journal::recordStrike(const Agent &agent, const Target &target,
                           const Mission &mission) {
    if (entries_.size() >= capacity_) {
        entries_.pop_front();
    }
    JournalEntry entry;
    entry.kind = "strike";
    entry.first_id = agent.agent_id;
    entry.second_id = target.target_id;
    entry.score = agent.score;
    entry.strikes = agent.strikes;
    entry.detections = agent.detections;
    entry.target_active = target.active;
    entry.alert = mission.alert;
    entry.turn = mission.turn;
    entry.status = mission.status;
    entry.silent_hits = mission.silent_hits;
    entries_.push_back(entry);
}

int Journal::rollback(int steps, Registry &registry, Mission &mission) {
    if (steps < 1) {
        throw Fault("RANGE");
    }
    if (entries_.empty()) {
        throw Fault("EMPTY");
    }
    if (steps > static_cast<int>(entries_.size())) {
        throw Fault("LIMIT");
    }
    int reverted = 0;
    while (reverted < steps) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "agent") {
            registry.removeAgent(entry.first_id);
        } else if (entry.kind == "target") {
            registry.removeTarget(entry.first_id);
        } else if (entry.kind == "strike") {
            Agent &agent = registry.getAgentMutable(entry.first_id);
            Target &target = registry.getTargetMutable(entry.second_id);
            agent.score = entry.score;
            agent.strikes = entry.strikes;
            agent.detections = entry.detections;
            target.active = entry.target_active;
            mission.alert = entry.alert;
            mission.turn = entry.turn;
            mission.status = entry.status;
            mission.silent_hits = entry.silent_hits;
        }
        reverted += 1;
    }
    return reverted;
}
