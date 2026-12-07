#include "common.hpp"

using namespace std;
using namespace engine;

static const vector<string> METRICS = {"count", "span", "mean", "score"};

bool engine::evaluate_metrics(const Track &track, Stats &stats) {
    if (track.keys.empty()) {
        return false;
    }
    vector<i64> values;
    for (const Keyframe &key : track.keys) {
        values.push_back(key.value);
    }
    sort(values.begin(), values.end());
    i64 count = static_cast<i64>(values.size());
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    stats.count = count;
    stats.min = values.front();
    stats.max = values.back();
    stats.mean = total / count;
    if (count % 2 == 1) {
        stats.median = values[static_cast<size_t>(count / 2)];
    } else {
        stats.median = (values[static_cast<size_t>(count / 2 - 1)] +
                        values[static_cast<size_t>(count / 2)]) / 2;
    }
    stats.p90 = values[static_cast<size_t>((count - 1) * 90 / 100)];
    stats.span = stats.max - stats.min;
    stats.score = (stats.mean + stats.median + stats.p90) / 3;
    return true;
}

vector<string> engine::report_lines(const Registry &registry, const Args &args) {
    require_keys(args, {"track"}, {"track"});
    string name = decode_name(args.at("track"));
    const Track *track = registry.find(name);
    if (track == nullptr) {
        throw LexError("NOT_FOUND");
    }
    Stats stats;
    if (!evaluate_metrics(*track, stats)) {
        throw LexError("EMPTY");
    }
    return {"REPORT track=" + name + " count=" + to_string(stats.count) +
            " min=" + to_string(stats.min) + " max=" + to_string(stats.max) +
            " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
            " p90=" + to_string(stats.p90) + " score=" + to_string(stats.score)};
}

vector<string> engine::leaderboard_lines(const Registry &registry, const Args &args) {
    require_keys(args, {"metric", "limit"}, {"metric"});
    string metric = decode_enum(args.at("metric"), METRICS);
    i64 limit = decode_int(args.count("limit") == 0 ? "3" : args.at("limit"), 1, 32);
    vector<pair<string, i64>> rows;
    for (const Track &track : registry.tracks) {
        Stats stats;
        i64 value = evaluate_metrics(track, stats) ? stats.mean : 0;
        if (metric == "count" && evaluate_metrics(track, stats)) {
            value = stats.count;
        } else if (metric == "span" && evaluate_metrics(track, stats)) {
            value = stats.span;
        } else if (metric == "score" && evaluate_metrics(track, stats)) {
            value = stats.score;
        } else if (metric == "mean" && evaluate_metrics(track, stats)) {
            value = stats.mean;
        }
        rows.push_back({track.name, value});
    }
    sort(rows.begin(), rows.end(), [](const pair<string, i64> &left,
                                      const pair<string, i64> &right) {
        if (left.second != right.second) {
            return left.second > right.second;
        }
        return left.first < right.first;
    });
    if (static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    vector<string> lines = {"LEADERBOARD metric=" + metric};
    for (size_t i = 0; i < rows.size(); ++i) {
        lines.push_back("RANK " + to_string(i + 1) + " track=" + rows[i].first +
                        " value=" + to_string(rows[i].second));
    }
    return lines;
}
