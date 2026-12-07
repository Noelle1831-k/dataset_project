#include "common.hpp"

namespace engine {
using namespace std;

Registry::Registry() : sampleTotal_(0) {}

bool Registry::has(const string &aid) const {
    return athletes_.find(aid) != athletes_.end();
}

Athlete &Registry::get(const string &aid) {
    auto it = athletes_.find(aid);
    if (it == athletes_.end()) {
        throw EngineError("NO_ATHLETE");
    }
    return it->second;
}

const Athlete &Registry::get(const string &aid) const {
    auto it = athletes_.find(aid);
    if (it == athletes_.end()) {
        throw EngineError("NO_ATHLETE");
    }
    return it->second;
}

Athlete &Registry::add(Athlete athlete) {
    if (has(athlete.aid)) {
        throw EngineError("DUP_ID");
    }
    string aid = athlete.aid;
    athletes_.emplace(aid, athlete);
    return athletes_.at(aid);
}

i64 Registry::storeSample(Athlete &athlete, i64 tick, const string &joint, i64 angle) {
    i64 accuracy = appendSample(athlete, tick, joint, angle);
    sampleTotal_ += 1;
    return accuracy;
}

size_t Registry::size() const {
    return athletes_.size();
}

i64 Registry::scoredCount() const {
    i64 count = 0;
    for (const auto &entry : athletes_) {
        if (!entry.second.samples.empty()) {
            count += 1;
        }
    }
    return count;
}

vector<string> Registry::orderedIds() const {
    vector<string> ids;
    ids.reserve(athletes_.size());
    for (const auto &entry : athletes_) {
        ids.push_back(entry.first);
    }
    return ids;
}

vector<Athlete *> Registry::allAthletes() {
    vector<Athlete *> result;
    result.reserve(athletes_.size());
    for (auto &entry : athletes_) {
        result.push_back(&entry.second);
    }
    return result;
}

bool Registry::empty() const {
    return athletes_.empty();
}

i64 Registry::sampleCount() const {
    return sampleTotal_;
}

}  // namespace engine
