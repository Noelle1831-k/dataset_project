#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Racer& racer) {
    items_[racer.racer_id] = racer;
}

Racer* Registry::get(const string& racer_id) {
    auto found = items_.find(racer_id);
    return found == items_.end() ? nullptr : &found->second;
}

const Racer* Registry::get(const string& racer_id) const {
    auto found = items_.find(racer_id);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string& racer_id) const {
    return items_.count(racer_id) != 0;
}

Racer Registry::remove(const string& racer_id) {
    Racer removed = items_.at(racer_id);
    items_.erase(racer_id);
    return removed;
}

vector<Racer*> Registry::all() {
    vector<Racer*> racers;
    racers.reserve(items_.size());
    for (auto& entry : items_) {
        racers.push_back(&entry.second);
    }
    return racers;
}

vector<const Racer*> Registry::view() const {
    vector<const Racer*> racers;
    racers.reserve(items_.size());
    for (const auto& entry : items_) {
        racers.push_back(&entry.second);
    }
    return racers;
}

size_t Registry::count() const {
    return items_.size();
}

size_t Registry::active_count() const {
    size_t total = 0;
    for (const auto& entry : items_) {
        if (is_active(entry.second)) {
            total += 1;
        }
    }
    return total;
}

size_t Registry::finished_count() const {
    size_t total = 0;
    for (const auto& entry : items_) {
        if (entry.second.status == "finished") {
            total += 1;
        }
    }
    return total;
}

vector<Racer> Registry::snapshot() const {
    vector<Racer> copied;
    copied.reserve(items_.size());
    for (const auto& entry : items_) {
        copied.push_back(entry.second);
    }
    return copied;
}

void Registry::replace(const vector<Racer>& racers) {
    items_.clear();
    for (const Racer& racer : racers) {
        items_.emplace(racer.racer_id, racer);
    }
}
