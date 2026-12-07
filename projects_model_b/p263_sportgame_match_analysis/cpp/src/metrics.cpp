#include "common.hpp"

#include <set>

using namespace std;
using namespace engine;

namespace {

struct SportBucket {
    i64 count = 0;
    i64 recorded = 0;
    i64 total = 0;
};

}  // namespace

i64 engine::median_of(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t n = values.size();
    size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

i64 engine::p90_of(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    i64 n = static_cast<i64>(values.size());
    i64 index = (n * 90 + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= n) {
        index = n - 1;
    }
    return values[static_cast<size_t>(index)];
}

Stats engine::summarize(const Registry& reg) {
    Stats stats;
    for (const Match& match : reg.all_matches()) {
        if (match.recorded) {
            stats.scores.push_back(performance_score(match));
        }
    }
    for (i64 score : stats.scores) {
        stats.total += score;
    }
    if (!stats.scores.empty()) {
        stats.mean = stats.total / static_cast<i64>(stats.scores.size());
        stats.median = median_of(stats.scores);
        stats.p90 = p90_of(stats.scores);
        stats.maximum = *std::max_element(stats.scores.begin(), stats.scores.end());
        stats.minimum = *std::min_element(stats.scores.begin(), stats.scores.end());
    }
    for (i64 score : stats.scores) {
        if (score > stats.mean && score * 100 >= stats.mean * 175) {
            stats.outliers += 1;
        }
    }
    return stats;
}

vector<string> engine::sports_rollup(const Registry& reg) {
    map<string, SportBucket> groups;
    for (const Match& match : reg.all_matches()) {
        SportBucket& bucket = groups[match.sport];
        bucket.count += 1;
        if (match.recorded) {
            bucket.recorded += 1;
            bucket.total += performance_score(match);
        }
    }
    vector<string> lines;
    for (const auto& entry : groups) {
        const SportBucket& bucket = entry.second;
        i64 mean = bucket.recorded > 0 ? bucket.total / bucket.recorded : 0;
        lines.push_back("SPORT " + entry.first + " count=" +
                        std::to_string(bucket.count) + " recorded=" +
                        std::to_string(bucket.recorded) + " mean=" +
                        std::to_string(mean));
    }
    return lines;
}

Result engine::report_all(const Registry& reg) {
    Stats stats = summarize(reg);
    vector<string> lines;
    lines.push_back("OK STATS count=" + std::to_string(reg.count()) +
                    " recorded=" + std::to_string(reg.recorded_count()) +
                    " pending=" + std::to_string(reg.pending_count()));
    lines.push_back("TOTAL_SCORE " + std::to_string(stats.total));
    lines.push_back("MEAN " + std::to_string(stats.mean));
    lines.push_back("MEDIAN " + std::to_string(stats.median));
    lines.push_back("P90 " + std::to_string(stats.p90));
    lines.push_back("MAX " + std::to_string(stats.maximum));
    lines.push_back("MIN " + std::to_string(stats.minimum));
    lines.push_back("OUTLIERS " + std::to_string(stats.outliers));
    set<string> sports;
    for (const Match& match : reg.all_matches()) {
        sports.insert(match.sport);
    }
    lines.push_back("SPORTS " + std::to_string(sports.size()));
    vector<string> rollup = sports_rollup(reg);
    lines.insert(lines.end(), rollup.begin(), rollup.end());
    return success(lines);
}

Result engine::report_match(const Registry& reg, const Match& match) {
    vector<string> lines;
    i64 score = performance_score(match);
    lines.push_back("OK REPORT " + match.id);
    lines.push_back("SPORT " + match.sport);
    lines.push_back("TEAMS " + match.home + " vs " + match.away);
    lines.push_back("STATUS " + status_text(match));
    lines.push_back("METRICS goals=" + render_metric(match, "goals") +
                    " assists=" + render_metric(match, "assists") +
                    " minutes=" + render_metric(match, "minutes"));
    lines.push_back("SCORE " + std::to_string(score));
    if (!match.recorded) {
        lines.push_back("RANK -/" + std::to_string(reg.recorded_count()));
        lines.push_back("PERCENTILE 0");
    } else {
        vector<i64> peers;
        for (const Match& peer : reg.all_matches()) {
            if (peer.recorded) {
                peers.push_back(performance_score(peer));
            }
        }
        i64 total = static_cast<i64>(peers.size());
        i64 rank = 1;
        i64 lower = 0;
        for (i64 value : peers) {
            if (value > score) {
                rank += 1;
            }
            if (value < score) {
                lower += 1;
            }
        }
        i64 band = total > 1 ? (10000 * lower) / (total - 1) : 10000;
        lines.push_back("RANK " + std::to_string(rank) + "/" + std::to_string(total));
        lines.push_back("PERCENTILE " + std::to_string(band));
    }
    lines.push_back("VERDICT " + verdict_for(score, match.recorded));
    return success(lines);
}
