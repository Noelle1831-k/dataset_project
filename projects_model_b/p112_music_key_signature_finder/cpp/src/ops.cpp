#include "common.hpp"

namespace engine {
using namespace std;
using namespace engine::dom;
using namespace engine::metrics;
using namespace engine::search;

vector<string> Engine::registerTrack(const string& id, const vector<int>& notes) {
    if (registry_.contains(id)) throw CliError{Status::Conflict, "id=" + id};
    Track track = buildTrack(id, notes);
    journal_.record("REGISTER", nullptr, false, registry_.revision(), id);
    registry_.add(track);
    registry_.bumpRevision();
    return {"OK REGISTER id=" + id + " notes=" + to_string(notes.size())};
}

vector<string> Engine::updateTrack(const string& id, const vector<int>& notes) {
    Track& prior = registry_.requireMutable(id);
    if (notes.empty() || static_cast<int>(notes.size()) > MAX_NOTES)
        throw CliError{Status::BadArg, ""};
    journal_.record("UPDATE", &prior, true, registry_.revision(), id);
    registry_.updateNotes(id, notes);
    registry_.bumpRevision();
    return {"OK UPDATE id=" + id + " notes=" + to_string(notes.size())};
}

vector<string> Engine::removeTrack(const string& id) {
    const Track& prior = registry_.require(id);
    journal_.record("REMOVE", &prior, true, registry_.revision(), id);
    registry_.drop(id);
    registry_.bumpRevision();
    return {"OK REMOVE id=" + id};
}

vector<string> Engine::analyze(const string& id) {
    Track& track = registry_.requireMutable(id);
    journal_.record("ANALYZE", &track, true, registry_.revision(), id);
    Analysis result = inferKey(track.notes);
    track.analyzed = true;
    track.tonic = result.tonic;
    track.mode = result.mode;
    track.confidence = result.confidence;
    track.signature = result.signature;
    registry_.bumpRevision();
    return {"OK ANALYZE id=" + id + " key=" + keyToken(result.tonic, result.mode) +
            " signature=" + formatSignature(result.signature) +
            " confidence_bp=" + to_string(result.confidence) +
            " notes=" + to_string(track.notes.size()) +
            " unique=" + to_string(result.uniqueDegrees) +
            " tonic_hits=" + to_string(result.tonicHits)};
}

vector<string> Engine::filterTracks(bool modeSet, const string& mode,
                                    bool tonicSet, int tonic, int minConfidence) {
    vector<Track> rows = engine::search::filterTracks(
        registry_.allTracks(), modeSet, mode, tonicSet, tonic, minConfidence);
    Rollup summary = engine::metrics::rollup(rows);
    string ids;
    for (const Track& track : rows) {
        if (!ids.empty()) ids += ",";
        ids += track.id;
    }
    if (ids.empty()) ids = "none";
    return {"OK FILTER count=" + to_string(rows.size()) + " ids=" + ids +
            " avg_bp=" + to_string(summary.avg) +
            " median_bp=" + to_string(summary.median) +
            " p90_bp=" + to_string(summary.p90) +
            " outliers=" + to_string(summary.outliers)};
}

vector<string> Engine::leaderboard(int limit, bool modeSet, const string& mode) {
    vector<Track> rows = engine::search::leaderboard(
        registry_.allTracks(), limit, modeSet, mode);
    vector<string> lines = {"OK LEADERBOARD count=" + to_string(rows.size())};
    for (size_t index = 0; index < rows.size(); ++index) {
        const Track& track = rows[index];
        lines.push_back("ROW rank=" + to_string(index + 1) + " id=" + track.id +
                        " key=" + keyToken(track.tonic, track.mode) +
                        " signature=" + formatSignature(track.signature) +
                        " confidence_bp=" + to_string(track.confidence) +
                        " notes=" + to_string(track.notes.size()));
    }
    return lines;
}

vector<string> Engine::rollback(int steps) {
    i64 revision = journal_.rollback(registry_, steps);
    return {"OK ROLLBACK steps=" + to_string(steps) + " revision=" + to_string(revision) +
            " active=" + to_string(registry_.count())};
}
}
