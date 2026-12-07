#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::compute_score(const Track &track) {
    i64 magnitude = llabs(track.offset);
    i64 penalty = min<i64>(4000, magnitude / 10);
    i64 bonus = min<i64>(1000, track.cues / 10);
    i64 value = track.confidence + bonus - penalty;
    return max<i64>(0, min<i64>(10000, value));
}

string engine::classify_status(const Track &track) {
    i64 score = compute_score(track);
    if (score >= 8000) return "SYNCED";
    if (score >= 5000) return "REVIEW";
    return "CRITICAL";
}

Track engine::clone_track(const Track &track) {
    return Track{track.id, track.lang, track.cues, track.offset, track.confidence};
}

bool engine::track_invariant(const Track &track) {
    return track.cues >= 1 && track.cues <= 50000
        && track.offset >= -200000 && track.offset <= 200000
        && track.confidence >= 0 && track.confidence <= 10000;
}

CommandResult engine::make_ok(vector<string> lines) {
    CommandResult result;
    result.ok = true;
    result.lines = std::move(lines);
    return result;
}

CommandResult engine::make_error(const string &code) {
    CommandResult result;
    result.ok = false;
    result.error = code;
    return result;
}
