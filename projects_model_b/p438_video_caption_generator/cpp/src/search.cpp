#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::metric_value(const Video& video, const string& metric) {
    if (metric == "cues") return static_cast<i64>(video.cues.size());
    if (metric == "coverage") return video.coverage_bp();
    return video.chars();
}

vector<const Video*> engine::filter_videos(const VideoRegistry& registry,
                                           const string& lang, bool has_lang,
                                           i64 low, bool has_low,
                                           i64 high, bool has_high) {
    vector<const Video*> selected;
    for (const Video* video : registry.const_videos()) {
        if (has_lang && video->lang != lang) continue;
        if (has_low && video->dur_ms < low) continue;
        if (has_high && video->dur_ms > high) continue;
        selected.push_back(video);
    }
    return selected;
}

vector<const Video*> engine::rank_videos(const vector<const Video*>& videos,
                                         const string& metric, i64 limit) {
    vector<const Video*> ordered = videos;
    sort(ordered.begin(), ordered.end(), [&metric](const Video* left, const Video* right) {
        const i64 delta = metric_value(*left, metric) - metric_value(*right, metric);
        if (delta != 0) return delta > 0;
        return left->vid < right->vid;
    });
    size_t take = static_cast<size_t>(limit);
    if (take > ordered.size()) take = ordered.size();
    ordered.resize(take);
    return ordered;
}

Leaderboard engine::decode_leaderboard(const map<string, string>& pairs,
                                        const VideoRegistry& registry) {
    Leaderboard result;
    string problem = only_keys(pairs, {"metric", "limit", "lang", "min_ms", "max_ms"});
    if (!problem.empty()) {
        result.error = problem;
        return result;
    }
    if (pairs.find("metric") == pairs.end() || pairs.find("limit") == pairs.end()) {
        result.error = "ARG";
        return result;
    }
    const string metric = pairs.at("metric");
    if (metric != "cues" && metric != "coverage" && metric != "chars") {
        result.error = "ARG";
        return result;
    }
    i64 limit = 0;
    if (!parse_int(pairs.at("limit"), 1, 100, limit, problem)) {
        result.error = problem;
        return result;
    }
    bool has_lang = pairs.find("lang") != pairs.end();
    const string lang = has_lang ? pairs.at("lang") : "";
    if (has_lang && !valid_tag(lang, 12)) {
        result.error = "ARG";
        return result;
    }
    bool has_low = pairs.find("min_ms") != pairs.end();
    bool has_high = pairs.find("max_ms") != pairs.end();
    i64 low = 0;
    i64 high = 0;
    if (has_low && !parse_int(pairs.at("min_ms"), 0, 3600000, low, problem)) {
        result.error = problem;
        return result;
    }
    if (has_high && !parse_int(pairs.at("max_ms"), 0, 3600000, high, problem)) {
        result.error = problem;
        return result;
    }
    if (has_low && has_high && low > high) {
        result.error = "RANGE";
        return result;
    }
    const vector<const Video*> filtered =
        filter_videos(registry, lang, has_lang, low, has_low, high, has_high);
    result.ok = true;
    result.metric = metric;
    result.selected = rank_videos(filtered, metric, limit);
    return result;
}
