#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

EngineError domainError(Status status, const string &code) {
    return {status, code};
}

bool supportedSport(const string &sport) {
    return sport == "running" || sport == "cycling"
        || sport == "swimming" || sport == "lifting";
}

} // namespace

string engine::validateSport(const string &sport) {
    if (!supportedSport(sport)) {
        throw domainError(Status::BadSport, "SPORT");
    }
    return sport;
}

Athlete engine::makeAthlete(const string &athleteId, const string &sport) {
    Athlete athlete;
    athlete.athleteId = athleteId;
    athlete.sport = validateSport(sport);
    return athlete;
}

Performance engine::makePerformance(const string &game, i64 score, i64 minutes, i64 seq) {
    if (score < 0 || score > 1000) {
        throw domainError(Status::BadArg, "ARG");
    }
    if (minutes < 1 || minutes > 600) {
        throw domainError(Status::BadArg, "ARG");
    }
    Performance record;
    record.game = game;
    record.score = score;
    record.minutes = minutes;
    record.seq = seq;
    return record;
}

vector<Performance> engine::orderedRecords(const map<string, Performance> &records) {
    vector<Performance> ordered;
    ordered.reserve(records.size());
    for (const auto &item : records) {
        ordered.push_back(item.second);
    }
    sort(ordered.begin(), ordered.end(), [](const Performance &left, const Performance &right) {
        return left.seq < right.seq;
    });
    return ordered;
}
