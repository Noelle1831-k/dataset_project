#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Racer& racer) {
    if (entries_.count(racer.ident) != 0) return false;
    entries_[racer.ident] = racer;
    return true;
}

Racer* Registry::find(const string& ident) {
    auto found = entries_.find(ident);
    return found == entries_.end() ? nullptr : &found->second;
}

const Racer* Registry::find(const string& ident) const {
    auto found = entries_.find(ident);
    return found == entries_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string& ident) {
    return entries_.erase(ident) > 0;
}

vector<Racer> Registry::all_racers() const {
    vector<Racer> values;
    values.reserve(entries_.size());
    for (const auto& item : entries_) values.push_back(item.second);
    return values;
}

int Registry::count() const {
    return static_cast<int>(entries_.size());
}

i64 Registry::total_runs() const {
    i64 total = 0;
    for (const auto& item : entries_) total += item.second.runs;
    return total;
}

i64 Registry::total_points() const {
    i64 total = 0;
    for (const auto& item : entries_) total += item.second.points;
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.rev = revision_;
    state.racers.reserve(entries_.size());
    for (const auto& item : entries_) state.racers.push_back(item.second);
    return state;
}

void Registry::restore(const Snapshot& state) {
    entries_.clear();
    for (const Racer& racer : state.racers) entries_[racer.ident] = racer;
    revision_ = state.rev;
}
