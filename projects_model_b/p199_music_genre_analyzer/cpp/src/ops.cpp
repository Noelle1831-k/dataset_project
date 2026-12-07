#include "common.hpp"

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::registerTrack(const string &id, const string &genre, i64 confidence,
                                      i64 energy, i64 tempo, string &line) {
    if (!rangesValid(confidence, energy, tempo)) {
        return Status::Range;
    }
    Track existing;
    if (registry_.get(id, existing)) {
        return Status::Duplicate;
    }
    registry_.add(makeTrack(id, genre, confidence, energy, tempo));
    journal_.record("REGISTER", id);
    line = "OK REGISTERED " + id + " " + genre + " " + to_string(confidence);
    return Status::Ok;
}

Status OperationEngine::updateTrack(const string &id, const map<string, i64> &changes,
                                    string &line) {
    Track track;
    if (!registry_.get(id, track)) {
        return Status::NotFound;
    }
    Track candidate = applyUpdates(track, changes);
    if (!rangesValid(candidate.confidence, candidate.energy, candidate.tempo)) {
        return Status::Range;
    }
    registry_.replace(candidate);
    journal_.record("UPDATE", id, track);
    line = "OK UPDATED " + id + " " + to_string(candidate.confidence) + " " +
           to_string(candidate.energy) + " " + to_string(candidate.tempo);
    return Status::Ok;
}

Status OperationEngine::removeTrack(const string &id, string &line) {
    Track track;
    if (!registry_.remove(id, track)) {
        return Status::NotFound;
    }
    journal_.record("REMOVE", id, track);
    line = "OK REMOVED " + id;
    return Status::Ok;
}

Status OperationEngine::rollback(string &line) {
    Undo entry;
    if (!journal_.pop(entry)) {
        return Status::Empty;
    }
    if (entry.operation == "REGISTER") {
        Track ignored;
        registry_.remove(entry.id, ignored);
    } else if (entry.operation == "UPDATE") {
        registry_.replace(entry.prior);
    } else if (entry.operation == "REMOVE") {
        registry_.putBack(entry.prior);
    }
    line = "OK ROLLBACK " + entry.operation + " " + entry.id;
    return Status::Ok;
}

} // namespace engine
