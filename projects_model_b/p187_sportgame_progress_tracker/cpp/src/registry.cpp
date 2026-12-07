#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

EngineError registryError(Status status, const string &code) {
    return {status, code};
}

} // namespace

Athlete &Registry::lookup(const string &athleteId) {
    auto found = athletes_.find(athleteId);
    if (found == athletes_.end()) {
        throw registryError(Status::NotFound, "NOT_FOUND");
    }
    return found->second;
}

Athlete *Registry::find(const string &athleteId) {
    auto found = athletes_.find(athleteId);
    return found == athletes_.end() ? nullptr : &found->second;
}

Athlete &Registry::registerProfile(const string &athleteId, const string &sport) {
    if (athletes_.count(athleteId) > 0) {
        throw registryError(Status::Exists, "EXISTS");
    }
    Athlete athlete = makeAthlete(athleteId, sport);
    auto inserted = athletes_.emplace(athleteId, std::move(athlete));
    return inserted.first->second;
}

Performance Registry::logPerformance(const string &athleteId, const string &game,
                                     i64 score, i64 minutes) {
    Athlete &athlete = lookup(athleteId);
    if (athlete.records.count(game) > 0) {
        throw registryError(Status::Exists, "EXISTS");
    }
    Performance record = makePerformance(game, score, minutes, nextSeq_);
    ++nextSeq_;
    athlete.records[game] = record;
    return record;
}

UpdateSnapshot Registry::updatePerformance(const string &athleteId, const string &game,
                                          i64 score, i64 minutes) {
    Athlete &athlete = lookup(athleteId);
    auto found = athlete.records.find(game);
    if (found == athlete.records.end()) {
        throw registryError(Status::NotFound, "NOT_FOUND");
    }
    const i64 sequence = found->second.seq;
    UpdateSnapshot snapshot;
    snapshot.oldScore = found->second.score;
    snapshot.oldMinutes = found->second.minutes;
    snapshot.record = makePerformance(game, score, minutes, sequence);
    athlete.records[game] = snapshot.record;
    return snapshot;
}

Performance Registry::removePerformance(const string &athleteId, const string &game) {
    Athlete &athlete = lookup(athleteId);
    auto found = athlete.records.find(game);
    if (found == athlete.records.end()) {
        throw registryError(Status::NotFound, "NOT_FOUND");
    }
    Performance record = found->second;
    athlete.records.erase(found);
    return record;
}

void Registry::dropAthlete(const string &athleteId) {
    athletes_.erase(athleteId);
}

void Registry::dropGame(const string &athleteId, const string &game) {
    Athlete *athlete = find(athleteId);
    if (athlete != nullptr) {
        athlete->records.erase(game);
    }
}

void Registry::restoreGame(const string &athleteId, const Performance &record) {
    Athlete *athlete = find(athleteId);
    if (athlete != nullptr) {
        athlete->records[record.game] = record;
    }
}

void Registry::restoreValues(const string &athleteId, const string &game,
                             i64 score, i64 minutes, i64 seq) {
    Athlete *athlete = find(athleteId);
    if (athlete == nullptr || athlete->records.count(game) == 0) {
        return;
    }
    athlete->records[game] = makePerformance(game, score, minutes, seq);
}

size_t Registry::athleteCount() const {
    return athletes_.size();
}

size_t Registry::performanceCount() const {
    size_t total = 0;
    for (const auto &item : athletes_) {
        total += item.second.records.size();
    }
    return total;
}
