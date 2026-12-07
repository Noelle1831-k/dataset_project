#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

EngineError opError(Status status, const string &code) {
    return {status, code};
}

Outcome success(const vector<string> &lines) {
    Outcome result;
    result.lines = lines;
    return result;
}

JournalEntry makeEntry(JournalKind kind, const string &athleteId) {
    JournalEntry entry;
    entry.kind = kind;
    entry.athleteId = athleteId;
    return entry;
}

} // namespace

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
    return registry_;
}

Outcome OperationEngine::applyRegister(const Params &params) {
    Athlete &athlete = registry_.registerProfile(params.at("athlete"), params.at("sport"));
    JournalEntry entry = makeEntry(JournalKind::Register, athlete.athleteId);
    journal_.record(entry);
    return success({"OK REGISTER athlete=" + athlete.athleteId + " sport=" + athlete.sport});
}

Outcome OperationEngine::applyLog(const Params &params) {
    Performance record = registry_.logPerformance(
        params.at("athlete"), params.at("game"),
        readBounded(params.at("score"), 0, 1000),
        readBounded(params.at("minutes"), 1, 600));
    JournalEntry entry = makeEntry(JournalKind::Log, params.at("athlete"));
    entry.game = record.game;
    entry.score = record.score;
    entry.minutes = record.minutes;
    entry.seq = record.seq;
    journal_.record(entry);
    ostringstream stream;
    stream << "OK LOG athlete=" << params.at("athlete") << " game=" << record.game
           << " score=" << record.score << " minutes=" << record.minutes;
    return success({stream.str()});
}

Outcome OperationEngine::applyUpdate(const Params &params) {
    UpdateSnapshot changed = registry_.updatePerformance(
        params.at("athlete"), params.at("game"),
        readBounded(params.at("score"), 0, 1000),
        readBounded(params.at("minutes"), 1, 600));
    JournalEntry entry = makeEntry(JournalKind::Update, params.at("athlete"));
    entry.game = changed.record.game;
    entry.score = changed.oldScore;
    entry.minutes = changed.oldMinutes;
    entry.seq = changed.record.seq;
    journal_.record(entry);
    ostringstream stream;
    stream << "OK UPDATE athlete=" << params.at("athlete") << " game=" << changed.record.game
           << " score=" << changed.record.score << " minutes=" << changed.record.minutes
           << " prev_score=" << changed.oldScore << " prev_minutes=" << changed.oldMinutes;
    return success({stream.str()});
}

Outcome OperationEngine::applyRemove(const Params &params) {
    Performance record = registry_.removePerformance(params.at("athlete"), params.at("game"));
    JournalEntry entry = makeEntry(JournalKind::Remove, params.at("athlete"));
    entry.game = record.game;
    entry.score = record.score;
    entry.minutes = record.minutes;
    entry.seq = record.seq;
    journal_.record(entry);
    ostringstream stream;
    stream << "OK REMOVE athlete=" << params.at("athlete") << " game=" << record.game
           << " score=" << record.score << " minutes=" << record.minutes;
    return success({stream.str()});
}

Outcome OperationEngine::applyRollback(const Params &params) {
    const i64 steps = readBounded(params.at("steps"), 1, 100);
    if (journal_.empty() || static_cast<i64>(journal_.depth()) < steps) {
        throw opError(Status::Empty, "EMPTY");
    }
    for (i64 index = 0; index < steps; ++index) {
        JournalEntry entry;
        if (!journal_.pop(entry)) {
            throw opError(Status::Empty, "EMPTY");
        }
        undo(entry);
    }
    ostringstream stream;
    stream << "OK ROLLBACK steps=" << steps << " applied=" << steps;
    return success({stream.str()});
}

void OperationEngine::undo(const JournalEntry &entry) {
    if (entry.kind == JournalKind::Register) {
        registry_.dropAthlete(entry.athleteId);
    } else if (entry.kind == JournalKind::Log) {
        registry_.dropGame(entry.athleteId, entry.game);
    } else if (entry.kind == JournalKind::Update) {
        registry_.restoreValues(entry.athleteId, entry.game,
                                entry.score, entry.minutes, entry.seq);
    } else if (entry.kind == JournalKind::Remove) {
        Performance snapshot = makePerformance(entry.game, entry.score, entry.minutes, entry.seq);
        registry_.restoreGame(entry.athleteId, snapshot);
    }
}
