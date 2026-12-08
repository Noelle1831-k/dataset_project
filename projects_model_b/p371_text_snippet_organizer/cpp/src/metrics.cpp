#include "common.hpp"

using namespace std;
using namespace engine;

static i64 percentile(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    i64 rank = (percent * static_cast<i64>(values.size()) + 99) / 100;
    size_t index = static_cast<size_t>(max<i64>(0, rank - 1));
    return values[index];
}

struct TagRollup {
    size_t unique;
    string winner;
    int winner_count;
};

static TagRollup tag_rollup(const vector<Snippet> &items) {
    unordered_map<string, int> counts;
    for (const Snippet &item : items) {
        for (const string &tag : item.tags) {
            counts[tag] += 1;
        }
    }
    if (counts.empty()) {
        return TagRollup{0, "-", 0};
    }
    string winner;
    int best = -1;
    for (const auto &entry : counts) {
        if (entry.second > best ||
            (entry.second == best && entry.first < winner)) {
            winner = entry.first;
            best = entry.second;
        }
    }
    return TagRollup{counts.size(), winner, best};
}

vector<string> engine::build_report(
    const vector<Snippet> &items,
    const unordered_map<string, string> &args) {
    require_keys(args, {}, {"top"});
    i64 top_n = parse_int(args, "top", 3, 0, 20);
    vector<i64> scores;
    for (const Snippet &item : items) {
        scores.push_back(item.score);
    }
    sort(scores.begin(), scores.end());
    i64 count = static_cast<i64>(items.size());
    i64 chars = 0;
    i64 total = 0;
    for (const Snippet &item : items) {
        chars += static_cast<i64>(item.body.size());
        total += item.score;
    }
    i64 mean = count ? total / count : 0;
    i64 p25 = percentile(scores, 25);
    i64 p50 = percentile(scores, 50);
    i64 p75 = percentile(scores, 75);
    i64 p90 = percentile(scores, 90);
    TagRollup rollup = tag_rollup(items);
    i64 outliers = 0;
    for (i64 value : scores) {
        if (value > mean * 2) {
            outliers += 1;
        }
    }
    vector<Snippet> ranked = items;
    sort(ranked.begin(), ranked.end(), [](const Snippet &left, const Snippet &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
    size_t chosen = min(static_cast<size_t>(top_n), ranked.size());
    string leader;
    for (size_t index = 0; index < chosen; ++index) {
        if (index) {
            leader += ",";
        }
        leader += ranked[index].id + ":" + to_string(ranked[index].score);
    }
    if (leader.empty()) {
        leader = "-";
    }
    return {
        "STATS count=" + to_string(count) + " chars=" + to_string(chars) +
            " mean=" + to_string(mean) + " median=" + to_string(p50),
        "PERCENTILES p25=" + to_string(p25) + " p50=" + to_string(p50) +
            " p75=" + to_string(p75) + " p90=" + to_string(p90),
        "TAGSTAT unique=" + to_string(rollup.unique) + " top=" + rollup.winner +
            ":" + to_string(rollup.winner_count),
        "OUTLIERS " + to_string(outliers),
        "TOP " + leader,
    };
}
