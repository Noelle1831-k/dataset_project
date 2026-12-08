#include "common.hpp"

namespace engine {
using namespace std;

static const vector<string> STATUS_ORDER = {"FREE", "BUSY", "HEAVY", "GRIDLOCK"};

static string statusKey(const string &status) {
    if (status == "FREE") return "free";
    if (status == "BUSY") return "busy";
    if (status == "HEAVY") return "heavy";
    return "gridlock";
}

i64 floorMean(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 lowerMedian(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

i64 nearestRank(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 rank = (percent * static_cast<i64>(ordered.size()) + 99) / 100;
    i64 index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= static_cast<i64>(ordered.size())) {
        index = static_cast<i64>(ordered.size()) - 1;
    }
    return ordered[static_cast<size_t>(index)];
}

string actionLine(const string &verb, const Segment &segment) {
    return "OK " + verb + " id=" + segment.id + " status=" + segment.status +
           " score=" + to_string(segment.score);
}

string reportEntityLine(const Segment &segment) {
    return "OK REPORT id=" + segment.id + " name=" + segment.name +
           " speed=" + to_string(segment.speed) + " flow=" + to_string(segment.flow) +
           " occ=" + to_string(segment.occ) + " score=" + to_string(segment.score) +
           " status=" + segment.status;
}

string aggregateLine(const vector<Segment> &segments,
                     const map<string, size_t> &counts,
                     const string &topId) {
    vector<i64> speeds;
    vector<i64> occupations;
    vector<i64> scores;
    for (const Segment &segment : segments) {
        speeds.push_back(segment.speed);
        occupations.push_back(segment.occ);
        scores.push_back(segment.score);
    }
    string line = "OK REPORT count=" + to_string(segments.size());
    for (const string &status : STATUS_ORDER) {
        auto found = counts.find(status);
        size_t count = found == counts.end() ? 0 : found->second;
        line += " " + statusKey(status) + "=" + to_string(count);
    }
    line += " avg_speed=" + to_string(floorMean(speeds));
    line += " avg_occ=" + to_string(floorMean(occupations));
    line += " avg_score=" + to_string(floorMean(scores));
    line += " median_speed=" + to_string(lowerMedian(speeds));
    line += " p90_score=" + to_string(nearestRank(scores, 90));
    line += " top_id=" + topId;
    return line;
}

string filterHeader(size_t total) {
    return "OK FILTER count=" + to_string(total);
}

string filterRow(const Segment &segment) {
    return "ROW id=" + segment.id + " score=" + to_string(segment.score) +
           " status=" + segment.status + " speed=" + to_string(segment.speed) +
           " occ=" + to_string(segment.occ);
}

string leaderboardHeader(size_t total) {
    return "OK LEADERBOARD count=" + to_string(total);
}

string leaderboardRow(size_t rank, const Segment &segment) {
    return "RANK rank=" + to_string(rank) + " id=" + segment.id +
           " score=" + to_string(segment.score) + " status=" + segment.status;
}

}  // namespace engine
