#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Outcome OperationEngine::registerTrack(const Args &args) {
    Outcome outcome;
    i64 tempo = 0;
    if (!toInt(args.get("tempo"), kTempoMin, kTempoMax, tempo)) {
        outcome.status = Status::BadArg;
        return outcome;
    }
    i64 bars = 0;
    if (!toInt(args.get("bars"), kBarsMin, kBarsMax, bars)) {
        outcome.status = Status::BadArg;
        return outcome;
    }
    i64 level = 0;
    if (!toInt(args.get("level"), kLevelMin, kLevelMax, level)) {
        outcome.status = Status::BadArg;
        return outcome;
    }
    Track track;
    const Status built = buildTrack(args.get("id"), args.get("member"),
                                    args.get("instrument"), tempo, bars, level, track);
    if (built != Status::Ok) {
        outcome.status = built;
        return outcome;
    }
    if (registry_.has(track.id)) {
        outcome.status = Status::Duplicate;
        return outcome;
    }
    journal_.record(registry_.snapshot());
    registry_.insert(track);
    outcome.lines.push_back("OK REGISTER " + track.id + " score=" +
                            to_string(trackScore(track)));
    return outcome;
}

Outcome OperationEngine::updateTrack(const Args &args) {
    Outcome outcome;
    const string field = toLower(args.get("field"));
    i64 low = 0;
    i64 high = 0;
    if (field == "tempo") {
        low = kTempoMin;
        high = kTempoMax;
    } else if (field == "bars") {
        low = kBarsMin;
        high = kBarsMax;
    } else if (field == "level") {
        low = kLevelMin;
        high = kLevelMax;
    } else {
        outcome.status = Status::BadArg;
        return outcome;
    }
    i64 value = 0;
    if (!toInt(args.get("value"), low, high, value)) {
        outcome.status = Status::BadArg;
        return outcome;
    }
    Track *track = registry_.lookupMutable(args.get("id"));
    if (track == nullptr) {
        outcome.status = Status::NotFound;
        return outcome;
    }
    journal_.record(registry_.snapshot());
    if (field == "tempo") {
        track->tempo = value;
    } else if (field == "bars") {
        track->bars = value;
    } else {
        track->level = value;
    }
    outcome.lines.push_back("OK UPDATE " + track->id + " score=" +
                            to_string(trackScore(*track)));
    return outcome;
}

Outcome OperationEngine::removeTrack(const Args &args) {
    Outcome outcome;
    const Track *track = registry_.lookup(args.get("id"));
    if (track == nullptr) {
        outcome.status = Status::NotFound;
        return outcome;
    }
    const string id = track->id;
    journal_.record(registry_.snapshot());
    registry_.erase(id);
    outcome.lines.push_back("OK REMOVE " + id);
    return outcome;
}

Outcome OperationEngine::rollback(const Args &args) {
    Outcome outcome;
    i64 steps = 0;
    if (!toInt(args.get("n"), 1, kMaxAbs, steps)) {
        outcome.status = Status::BadArg;
        return outcome;
    }
    const size_t count = static_cast<size_t>(steps);
    if (count > journal_.depth()) {
        outcome.status = Status::NoHistory;
        return outcome;
    }
    registry_.restore(journal_.rewind(count));
    outcome.lines.push_back("OK ROLLBACK n=" + to_string(steps) + " depth=" +
                            to_string(static_cast<i64>(journal_.depth())));
    return outcome;
}

}  // namespace engine
