#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::dispatch(const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "REGISTER") {
        return register_video(tokens);
    }
    if (command == "ADD") {
        return add_segment(tokens);
    }
    if (command == "UPDATE") {
        return update_segment(tokens);
    }
    if (command == "REMOVE") {
        return remove_segment(tokens);
    }
    if (command == "ROLLBACK") {
        return rollback(tokens);
    }
    if (command == "REPORT") {
        return report(tokens);
    }
    if (command == "LEADERBOARD") {
        return leaderboard(tokens);
    }
    return vector<string>{"ERR SYNTAX"};
}

vector<string> OperationEngine::register_video(const vector<string> &tokens) {
    if (!exact_arity(tokens, 3)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (!valid_id(tokens[1])) {
        return vector<string>{"ERR ARG"};
    }
    ParseResult duration = parse_integer(tokens[2]);
    if (!duration.ok) {
        return vector<string>{duration.error};
    }
    if (!valid_duration(duration.value)) {
        return vector<string>{"ERR RANGE"};
    }
    if (registry_.get_video(tokens[1]) != nullptr) {
        return vector<string>{"ERR EXISTS"};
    }
    journal_.record(registry_);
    Video video = make_video(tokens[1], duration.value);
    registry_.add_video(video);
    return vector<string>{format_registered(video)};
}

vector<string> OperationEngine::add_segment(const vector<string> &tokens) {
    if (!exact_arity(tokens, 6)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (!valid_id(tokens[1]) || !valid_id(tokens[2])) {
        return vector<string>{"ERR ARG"};
    }
    vector<i64> values;
    string error;
    if (!decode_required(tokens, 3, values, error)) {
        return vector<string>{error};
    }
    Video *video = registry_.get_video(tokens[1]);
    if (video == nullptr) {
        return vector<string>{"ERR NOTFOUND"};
    }
    if (!valid_interval(values[0], values[1], video->duration)) {
        return vector<string>{"ERR RANGE"};
    }
    if (!valid_score(values[2])) {
        return vector<string>{"ERR RANGE"};
    }
    if (video->segments.find(tokens[2]) != video->segments.end()) {
        return vector<string>{"ERR EXISTS"};
    }
    if (video->count() >= MAX_SEGMENTS) {
        return vector<string>{"ERR RANGE"};
    }
    journal_.record(registry_);
    Segment segment = make_segment(tokens[2], values[0], values[1], values[2]);
    video->segments[segment.sid] = segment;
    return vector<string>{format_added(*video, segment)};
}

vector<string> OperationEngine::update_segment(const vector<string> &tokens) {
    if (!exact_arity(tokens, 4)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (!valid_id(tokens[1]) || !valid_id(tokens[2])) {
        return vector<string>{"ERR ARG"};
    }
    ParseResult score = parse_integer(tokens[3]);
    if (!score.ok) {
        return vector<string>{score.error};
    }
    if (!valid_score(score.value)) {
        return vector<string>{"ERR RANGE"};
    }
    Video *video = registry_.get_video(tokens[1]);
    if (video == nullptr) {
        return vector<string>{"ERR NOTFOUND"};
    }
    Segment *segment = find_segment(*video, tokens[2]);
    if (segment == nullptr) {
        return vector<string>{"ERR NOTFOUND"};
    }
    journal_.record(registry_);
    segment->score = score.value;
    return vector<string>{format_updated(*video, *segment)};
}

vector<string> OperationEngine::remove_segment(const vector<string> &tokens) {
    if (!exact_arity(tokens, 3)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (!valid_id(tokens[1]) || !valid_id(tokens[2])) {
        return vector<string>{"ERR ARG"};
    }
    Video *video = registry_.get_video(tokens[1]);
    if (video == nullptr || video->segments.find(tokens[2]) == video->segments.end()) {
        return vector<string>{"ERR NOTFOUND"};
    }
    journal_.record(registry_);
    video->segments.erase(tokens[2]);
    return vector<string>{format_removed(*video, tokens[2])};
}

vector<string> OperationEngine::rollback(const vector<string> &tokens) {
    if (!exact_arity(tokens, 2)) {
        return vector<string>{"ERR SYNTAX"};
    }
    ParseResult steps = parse_integer(tokens[1]);
    if (!steps.ok) {
        return vector<string>{steps.error};
    }
    if (steps.value < 1 || steps.value > 1000) {
        return vector<string>{"ERR RANGE"};
    }
    Registry restored;
    if (!journal_.rollback(static_cast<int>(steps.value), restored)) {
        return vector<string>{"ERR EMPTY"};
    }
    registry_ = restored;
    return vector<string>{format_rollback(static_cast<int>(steps.value), registry_)};
}

vector<string> OperationEngine::report(const vector<string> &tokens) {
    if (!exact_arity(tokens, 3)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (!valid_id(tokens[1])) {
        return vector<string>{"ERR ARG"};
    }
    ParseResult budget = parse_integer(tokens[2]);
    if (!budget.ok) {
        return vector<string>{budget.error};
    }
    const Video *video = registry_.get_video(tokens[1]);
    if (video == nullptr) {
        return vector<string>{"ERR NOTFOUND"};
    }
    if (budget.value < 100 || budget.value > video->duration) {
        return vector<string>{"ERR RANGE"};
    }
    Reel reel = select_reel(*video, budget.value);
    if (reel.selected.empty()) {
        return vector<string>{"ERR EMPTY"};
    }
    return vector<string>{format_reel(*video, reel)};
}

vector<string> OperationEngine::leaderboard(const vector<string> &tokens) {
    if (!arity_between(tokens, 2, 4)) {
        return vector<string>{"ERR SYNTAX"};
    }
    ParseResult top_k = parse_integer(tokens[1]);
    if (!top_k.ok) {
        return vector<string>{top_k.error};
    }
    i64 min_total = 0;
    i64 min_segments = 0;
    if (tokens.size() >= 3) {
        ParseResult decoded = parse_integer(tokens[2]);
        if (!decoded.ok) {
            return vector<string>{decoded.error};
        }
        min_total = decoded.value;
    }
    if (tokens.size() == 4) {
        ParseResult decoded = parse_integer(tokens[3]);
        if (!decoded.ok) {
            return vector<string>{decoded.error};
        }
        min_segments = decoded.value;
    }
    if (top_k.value < 1 || top_k.value > 100) {
        return vector<string>{"ERR RANGE"};
    }
    if (min_total < 0 || min_total > 1000000000) {
        return vector<string>{"ERR RANGE"};
    }
    if (min_segments < 0 || min_segments > 1000) {
        return vector<string>{"ERR RANGE"};
    }
    vector<RankRow> rows = rank_videos(registry_, static_cast<int>(top_k.value),
                                       min_total, static_cast<int>(min_segments));
    return format_leaderboard(rows);
}
