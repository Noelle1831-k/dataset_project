#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository &repository, JournalLog &journal)
    : repository_(repository), journal_(journal) {}

Racer OperationEngine::registerRacer(const string &id, Car car, int pace, int grip) {
    if (repository_.get(id) != nullptr) throw OperationError("DUPLICATE");
    Racer racer = makeRacer(id, car, pace, grip);
    journal_.record(repository_);
    repository_.add(racer);
    return racer;
}

SprintResult OperationEngine::sprint(const string &id, int laps, int traffic, Weather weather) {
    Racer *racer = repository_.get(id);
    if (racer == nullptr) throw OperationError("NOT_FOUND");
    if (racer->penalty >= 100 || racer->status == RacerStatus::Banned) {
        throw OperationError("BANNED");
    }
    i64 total = raceTime(*racer, laps, traffic, weather);
    i64 points = awardPoints(total);
    journal_.record(repository_);
    racer->score += points;
    racer->runs += 1;
    racer->bestMs = racer->bestMs < 0 ? total : min(racer->bestMs, total);
    racer->status = RacerStatus::Raced;
    return SprintResult{total, points, *racer};
}

Racer OperationEngine::penalty(const string &id, int points) {
    Racer *racer = repository_.get(id);
    if (racer == nullptr) throw OperationError("NOT_FOUND");
    journal_.record(repository_);
    racer->penalty += points;
    racer->status = racer->penalty >= 100 ? RacerStatus::Banned : RacerStatus::Penalty;
    return *racer;
}
