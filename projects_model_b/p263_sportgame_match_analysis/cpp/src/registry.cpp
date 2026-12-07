#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Match& match) {
    items[match.id] = match;
    registrations += 1;
    mutations += 1;
}

Match* Registry::get(const string& match_id) {
    auto found = items.find(match_id);
    return found == items.end() ? nullptr : &found->second;
}

const Match* Registry::get(const string& match_id) const {
    auto found = items.find(match_id);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::has(const string& match_id) const {
    return items.find(match_id) != items.end();
}

bool Registry::remove(const string& match_id) {
    return items.erase(match_id) > 0;
}

i64 Registry::count() const {
    return static_cast<i64>(items.size());
}

i64 Registry::recorded_count() const {
    i64 total = 0;
    for (const auto& entry : items) {
        if (entry.second.recorded) {
            total += 1;
        }
    }
    return total;
}

i64 Registry::pending_count() const {
    return count() - recorded_count();
}

vector<string> Registry::ids() const {
    vector<string> ordered;
    for (const auto& entry : items) {
        ordered.push_back(entry.first);
    }
    std::sort(ordered.begin(), ordered.end());
    return ordered;
}

vector<Match> Registry::all_matches() const {
    vector<Match> rows;
    for (const string& match_id : ids()) {
        rows.push_back(items.at(match_id));
    }
    return rows;
}

Snapshot Registry::snapshot_of(const string& match_id) const {
    Snapshot snapshot;
    snapshot.id = match_id;
    const Match* current = get(match_id);
    snapshot.present = current != nullptr;
    if (current != nullptr) {
        snapshot.record = *current;
    }
    return snapshot;
}

void Registry::restore(const Snapshot& snapshot) {
    if (snapshot.present) {
        items[snapshot.id] = snapshot.record;
    } else {
        items.erase(snapshot.id);
    }
    mutations += 1;
}
