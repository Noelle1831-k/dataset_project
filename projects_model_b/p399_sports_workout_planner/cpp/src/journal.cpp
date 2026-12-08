#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t limit) : limit_(limit) {}

bool Journal::record(const string& action, const string& id,
                     int previous_weekly, const string& previous_goal) {
    if (entries_.size() >= limit_) {
        return false;
    }
    JournalEntry entry;
    entry.action = action;
    entry.id = id;
    entry.previous_weekly = previous_weekly;
    entry.previous_goal = previous_goal;
    entries_.push_back(entry);
    return true;
}

bool Journal::undo(Registry& registry, string& action, string& id) {
    if (entries_.empty()) {
        return false;
    }
    const JournalEntry entry = entries_.back();
    entries_.pop_back();
    if (entry.action == "PLAN") {
        registry.remove(entry.id);
    } else if (entry.action == "LOG") {
        Plan* plan = registry.get(entry.id);
        if (plan == nullptr || plan->sessions.empty()) {
            return false;
        }
        plan->sessions.pop_back();
    } else if (entry.action == "ADJUST") {
        Plan* plan = registry.get(entry.id);
        if (plan == nullptr) {
            return false;
        }
        plan->weekly = entry.previous_weekly;
        plan->goal = entry.previous_goal;
    }
    action = entry.action;
    id = entry.id;
    return true;
}

size_t Journal::depth() const {
    return entries_.size();
}

bool Journal::empty() const {
    return entries_.empty();
}
