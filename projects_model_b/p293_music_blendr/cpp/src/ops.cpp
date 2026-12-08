#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
vector<string> fail(Status status) {
    return {"ERR " + met_status_name(status)};
}
}  // namespace

vector<string> OperationEngine::load(const map<string, string> &args) {
    if (!lex_valid_id(args.at("id"))) return fail(Status::BadArg);
    i64 bpm = 0;
    i64 gain = 0;
    i64 beats = 0;
    if (!lex_int_arg(args, "bpm", BPM_MIN, BPM_MAX, bpm) ||
        !lex_int_arg(args, "gain", GAIN_MIN, GAIN_MAX, gain) ||
        !lex_int_arg(args, "beats", 1, 512, beats)) {
        return fail(Status::BadArg);
    }
    if (registry_.contains(args.at("id"))) return fail(Status::Exists);
    Track track = dom_make_track(args.at("id"), bpm, gain, beats);
    journal_.checkpoint(registry_);
    registry_.put(track);
    return {met_action_line("LOAD", track)};
}

vector<string> OperationEngine::update(const map<string, string> &args) {
    if (!lex_valid_id(args.at("id"))) return fail(Status::BadArg);
    i64 bpm = 0;
    i64 gain = 0;
    if (!lex_int_arg(args, "bpm", BPM_MIN, BPM_MAX, bpm) ||
        !lex_int_arg(args, "gain", GAIN_MIN, GAIN_MAX, gain)) {
        return fail(Status::BadArg);
    }
    const Track *old = registry_.find(args.at("id"));
    if (old == nullptr) return fail(Status::NotFound);
    Track track = dom_make_track(old->id, bpm, gain, old->beats);
    journal_.checkpoint(registry_);
    registry_.put(track);
    return {met_action_line("UPDATE", track)};
}

vector<string> OperationEngine::remove(const map<string, string> &args) {
    if (!lex_valid_id(args.at("id"))) return fail(Status::BadArg);
    if (!registry_.contains(args.at("id"))) return fail(Status::NotFound);
    journal_.checkpoint(registry_);
    registry_.remove(args.at("id"));
    return {"OK REMOVE id=" + args.at("id")};
}

vector<string> OperationEngine::blend(const map<string, string> &args) {
    if (!lex_valid_id(args.at("out")) || !lex_valid_id(args.at("a")) ||
        !lex_valid_id(args.at("b"))) {
        return fail(Status::BadArg);
    }
    i64 fade = 0;
    i64 shift = 0;
    if (!lex_int_arg(args, "fade", 0, FADE_MAX, fade) ||
        !lex_int_arg(args, "shift", -12, 12, shift)) {
        return fail(Status::BadArg);
    }
    const Track *left = registry_.find(args.at("a"));
    const Track *right = registry_.find(args.at("b"));
    if (left == nullptr || right == nullptr) return fail(Status::NotFound);
    if (registry_.contains(args.at("out"))) return fail(Status::Exists);
    Track track = dom_blend_track(args.at("out"), *left, *right, fade, shift);
    journal_.checkpoint(registry_);
    registry_.put(track);
    return {met_action_line("BLEND", track)};
}

vector<string> OperationEngine::rollback(const map<string, string> &args) {
    i64 steps = 0;
    if (!lex_int_arg(args, "steps", 1, 100, steps)) return fail(Status::BadArg);
    size_t undone = journal_.rollback(registry_, static_cast<size_t>(steps));
    if (undone == 0) return fail(Status::Empty);
    return {"OK ROLLBACK undone=" + to_string(undone) +
            " active=" + to_string(registry_.count())};
}

vector<string> OperationEngine::inspect(const map<string, string> &args) {
    if (!lex_valid_id(args.at("id"))) return fail(Status::BadArg);
    const Track *track = registry_.find(args.at("id"));
    if (track == nullptr) return fail(Status::NotFound);
    return {met_track_line(*track)};
}

vector<string> OperationEngine::leaderboard(const map<string, string> &args) {
    i64 limit = 0;
    const string &metric = args.at("metric");
    bool known = metric == "bpm" || metric == "gain" || metric == "beats" || metric == "energy";
    if (!known || !lex_int_arg(args, "n", 1, 20, limit)) return fail(Status::BadArg);
    vector<Track> tracks = registry_.all();
    if (tracks.empty()) return fail(Status::Empty);
    vector<string> lines;
    for (const RankRow &row : srch_rank_tracks(tracks, metric, static_cast<size_t>(limit))) {
        lines.push_back(met_rank_line(row));
    }
    lines.push_back(met_summary_line(tracks));
    return lines;
}
