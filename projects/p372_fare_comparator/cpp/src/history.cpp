#include "app.hpp"

HistoryEntry build_entry(const std::string &kind, const std::string &id, const Plan *plan) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = id;
    if (plan != nullptr) {
        entry.has_plan = true;
        entry.plan = *plan;
    }
    return entry;
}

void History::record(const std::string &kind, const std::string &id, const Plan *plan) {
    entries.push_back(build_entry(kind, id, plan));
    if (static_cast<int>(entries.size()) > MAX_HISTORY) {
        entries.erase(entries.begin());
    }
}

std::string History::undo(Store &store, long long steps) {
    if (steps < 1 || steps > MAX_HISTORY) {
        return "RANGE";
    }
    if (static_cast<long long>(entries.size()) < steps) {
        return "UNDO_RANGE";
    }
    long long restored = 0;
    while (restored < steps) {
        HistoryEntry entry = entries.back();
        entries.pop_back();
        if (entry.kind == "ADD") {
            remove_plan(store, entry.id);
        } else if (entry.kind == "TRIP") {
            remove_trip(store, entry.id);
        } else if (entry.kind == "UPDATE" || entry.kind == "DEL") {
            if (entry.has_plan) {
                store.plans[entry.plan.id] = entry.plan;
            }
        }
        restored += 1;
    }
    return "";
}

std::string parse_undo(const std::vector<std::string> &tokens, long long &steps) {
    steps = 1;
    if (tokens.size() == 1) {
        return "";
    }
    if (tokens.size() != 2) {
        return "ARGS";
    }
    long long value = 0;
    if (!parse_ll(tokens[1], 1, MAX_HISTORY, value)) {
        return "RANGE";
    }
    steps = value;
    return "";
}
