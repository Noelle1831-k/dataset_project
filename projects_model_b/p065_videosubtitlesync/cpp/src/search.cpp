#include "common.hpp"
using namespace std;
using namespace engine;

static const string *value_of(const vector<Pair> &pairs, const string &key) {
    for (const Pair &pair : pairs) {
        if (pair.key == key) return &pair.value;
    }
    return nullptr;
}

static string unknown_key(const vector<Pair> &pairs, const vector<string> &allowed) {
    for (const Pair &pair : pairs) {
        if (find(allowed.begin(), allowed.end(), pair.key) == allowed.end()) {
            return "UNKNOWN_KEY";
        }
    }
    return "";
}

CommandResult engine::filter_tracks(const Registry &registry, const vector<Pair> &pairs) {
    string bad = unknown_key(pairs,
        {"id", "lang", "min_conf", "max_conf", "min_offset", "max_offset"});
    if (!bad.empty()) return make_error(bad);
    if (pairs.empty()) return make_error("MISSING_ARG");
    bool has_id = false;
    bool has_lang = false;
    bool has_min_conf = false;
    bool has_max_conf = false;
    bool has_min_offset = false;
    bool has_max_offset = false;
    string id;
    string lang;
    i64 min_conf = 0;
    i64 max_conf = 10000;
    i64 min_offset = -200000;
    i64 max_offset = 200000;
    if (const string *raw = value_of(pairs, "id")) {
        TextResult decoded = decode_id(*raw);
        if (!decoded.ok) return make_error(decoded.error);
        has_id = true;
        id = decoded.value;
    }
    if (const string *raw = value_of(pairs, "lang")) {
        TextResult decoded = decode_lang(*raw);
        if (!decoded.ok) return make_error(decoded.error);
        has_lang = true;
        lang = decoded.value;
    }
    if (const string *raw = value_of(pairs, "min_conf")) {
        IntResult decoded = decode_int(*raw, 0, 10000);
        if (!decoded.ok) return make_error(decoded.error);
        has_min_conf = true;
        min_conf = decoded.value;
    }
    if (const string *raw = value_of(pairs, "max_conf")) {
        IntResult decoded = decode_int(*raw, 0, 10000);
        if (!decoded.ok) return make_error(decoded.error);
        has_max_conf = true;
        max_conf = decoded.value;
    }
    if (const string *raw = value_of(pairs, "min_offset")) {
        IntResult decoded = decode_int(*raw, -200000, 200000);
        if (!decoded.ok) return make_error(decoded.error);
        has_min_offset = true;
        min_offset = decoded.value;
    }
    if (const string *raw = value_of(pairs, "max_offset")) {
        IntResult decoded = decode_int(*raw, -200000, 200000);
        if (!decoded.ok) return make_error(decoded.error);
        has_max_offset = true;
        max_offset = decoded.value;
    }
    if (min_conf > max_conf || min_offset > max_offset) return make_error("RANGE");
    vector<string> lines;
    vector<Track> matched;
    for (const Track &track : registry.tracks_sorted()) {
        if (has_id && track.id != id) continue;
        if (has_lang && track.lang != lang) continue;
        if (has_min_conf && track.confidence < min_conf) continue;
        if (has_max_conf && track.confidence > max_conf) continue;
        if (has_min_offset && track.offset < min_offset) continue;
        if (has_max_offset && track.offset > max_offset) continue;
        matched.push_back(track);
    }
    lines.push_back("OK FILTER matches=" + to_string(matched.size()));
    for (const Track &track : matched) lines.push_back(format_track(track));
    return make_ok(lines);
}

CommandResult engine::leaderboard(const Registry &registry, const vector<Pair> &pairs) {
    string bad = unknown_key(pairs, {"metric", "limit", "lang"});
    if (!bad.empty()) return make_error(bad);
    if (pairs.size() < 2) return make_error("MISSING_ARG");
    if (pairs.size() > 3) return make_error("EXTRA_ARG");
    const string *metric_raw = value_of(pairs, "metric");
    const string *limit_raw = value_of(pairs, "limit");
    if (metric_raw == nullptr || limit_raw == nullptr) return make_error("MISSING_ARG");
    string metric = *metric_raw;
    if (metric != "score" && metric != "confidence" && metric != "offset") {
        return make_error("TYPE");
    }
    IntResult limit = decode_int(*limit_raw, 1, 50);
    if (!limit.ok) return make_error(limit.error);
    bool has_lang = false;
    string lang;
    if (const string *lang_raw = value_of(pairs, "lang")) {
        TextResult decoded = decode_lang(*lang_raw);
        if (!decoded.ok) return make_error(decoded.error);
        has_lang = true;
        lang = decoded.value;
    }
    vector<Track> candidates;
    for (const Track &track : registry.tracks_sorted()) {
        if (has_lang && track.lang != lang) continue;
        candidates.push_back(track);
    }
    sort(candidates.begin(), candidates.end(), [&metric](const Track &left, const Track &right) {
        if (metric == "offset") {
            i64 left_value = llabs(left.offset);
            i64 right_value = llabs(right.offset);
            if (left_value != right_value) return left_value < right_value;
        } else {
            i64 left_value = metric == "score" ? compute_score(left) : left.confidence;
            i64 right_value = metric == "score" ? compute_score(right) : right.confidence;
            if (left_value != right_value) return left_value > right_value;
        }
        return left.id < right.id;
    });
    size_t shown_count = candidates.size();
    if (static_cast<i64>(shown_count) > limit.value) {
        shown_count = static_cast<size_t>(limit.value);
    }
    vector<string> lines;
    lines.push_back("OK LEADERBOARD metric=" + metric + " count=" + to_string(shown_count));
    for (size_t index = 0; index < shown_count; ++index) {
        const Track &track = candidates[index];
        i64 value = metric == "score" ? compute_score(track)
            : metric == "confidence" ? track.confidence : llabs(track.offset);
        lines.push_back(to_string(index + 1) + " id=" + track.id + " value=" + to_string(value)
            + " score=" + to_string(compute_score(track)));
    }
    return make_ok(lines);
}
