#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool matches(const Frame& frame, const FilterClauses& clauses) {
    if (clauses.has_style && frame.style != clauses.style) return false;
    if (clauses.has_effect && frame.effect != clauses.effect) return false;
    const i64 score = frame.score();
    if (frame.width < clauses.min_width || frame.width > clauses.max_width) return false;
    return score >= clauses.min_score && score <= clauses.max_score;
}

}  // namespace

string filter_frames(const vector<Frame>& frames, const FilterClauses& clauses) {
    if (clauses.min_width > clauses.max_width || clauses.min_score > clauses.max_score) {
        throw ProtocolError{Status::BadArg, "ARG"};
    }
    vector<Frame> chosen;
    for (const Frame& frame : frames) {
        if (matches(frame, clauses)) chosen.push_back(frame);
    }
    chosen = sort_frames(chosen, clauses.sort_key);
    if (clauses.has_limit && static_cast<int>(chosen.size()) > clauses.limit) {
        chosen.resize(static_cast<size_t>(clauses.limit));
    }
    string output = "FILTER count=" + to_string(chosen.size());
    for (const Frame& frame : chosen) output += "\n" + frame.row();
    return output;
}

string leaderboard(const vector<Frame>& frames, int limit) {
    vector<Frame> chosen = sort_frames(frames, "score");
    if (static_cast<int>(chosen.size()) > limit) chosen.resize(static_cast<size_t>(limit));
    string output = "LEADERBOARD count=" + to_string(chosen.size());
    int rank = 1;
    for (const Frame& frame : chosen) {
        output += "\n" + to_string(rank) + " " + frame.frame_id + " score="
            + to_string(frame.score()) + " width=" + to_string(frame.width);
        ++rank;
    }
    return output;
}

}  // namespace engine
