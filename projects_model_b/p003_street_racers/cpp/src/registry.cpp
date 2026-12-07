#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry(int max_racers) : max_racers_(max_racers) {}

void Registry::reset(int max_racers) {
    max_racers_ = max_racers;
    racers_.clear();
    results_.clear();
}

int Registry::limit() const {
    return max_racers_;
}

int Registry::count() const {
    return static_cast<int>(racers_.size());
}

bool Registry::add(const Racer &racer) {
    if (static_cast<int>(racers_.size()) >= max_racers_) {
        return false;
    }
    racers_.push_back(racer);
    return true;
}

Racer *Registry::find(const string &rid) {
    for (Racer &racer : racers_) {
        if (racer.rid == rid) {
            return &racer;
        }
    }
    return nullptr;
}

const Racer *Registry::find(const string &rid) const {
    for (const Racer &racer : racers_) {
        if (racer.rid == rid) {
            return &racer;
        }
    }
    return nullptr;
}

void Registry::record(const Racer &racer, int score, int busted) {
    results_.push_back(RaceResult{racer.rid, racer.klass, score, busted});
}

Registry::Snapshot Registry::snapshot() const {
    Snapshot state;
    state.racers = racers_;
    state.result_count = results_.size();
    return state;
}

void Registry::restore(const Snapshot &state) {
    racers_ = state.racers;
    if (results_.size() > state.result_count) {
        results_.resize(state.result_count);
    }
}

const vector<Racer> &Registry::all() const {
    return racers_;
}

const vector<RaceResult> &Registry::results() const {
    return results_;
}
