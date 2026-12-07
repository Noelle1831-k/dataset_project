#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct ScoreStats {
    int count;
    int mean;
    int median;
    int minimum;
    int maximum;
    int p90;
    int outliers;
};

ScoreStats scoreStats(const vector<int> &scores) {
    vector<int> ordered = scores;
    sort(ordered.begin(), ordered.end());
    int count = static_cast<int>(ordered.size());
    i64 total = 0;
    for (int value : ordered) total += value;
    int mean = static_cast<int>(total / count);
    int median = ordered[static_cast<size_t>((count - 1) / 2)];
    int rank = (9 * count + 9) / 10;
    int p90 = ordered[static_cast<size_t>(rank - 1)];
    int outliers = 0;
    for (int value : ordered) {
        if (value < 25 || value > 75) outliers += 1;
    }
    return ScoreStats{count, mean, median, ordered.front(), ordered.back(),
                      p90, outliers};
}
}  // namespace

Reply engine::buildReport(const Registry &registry, const Request &request) {
    static const set<string> allowed = {"group"};
    if (!checkKeys(request, allowed)) return failureReply(Status::BadArg);
    string group = request.fields.count("group") != 0 ? request.fields.at("group") : "lang";
    if (group != "lang" && group != "topic" && group != "status") {
        return failureReply(Status::BadArg);
    }
    map<string, vector<Note>> buckets;
    for (const Note &note : registry.allNotes()) {
        string key = group == "lang" ? note.lang : group == "topic" ? note.topic : note.status;
        buckets[key].push_back(note);
    }
    vector<string> lines;
    for (const auto &entry : buckets) {
        vector<int> scores;
        int active = 0;
        int archived = 0;
        for (const Note &note : entry.second) {
            scores.push_back(note.score);
            if (note.status == "active") active += 1;
            if (note.status == "archived") archived += 1;
        }
        ScoreStats stats = scoreStats(scores);
        lines.push_back(
            "GROUP key=" + entry.first + " count=" + to_string(stats.count)
            + " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median)
            + " min=" + to_string(stats.minimum) + " max=" + to_string(stats.maximum)
            + " p90=" + to_string(stats.p90) + " active=" + to_string(active)
            + " archived=" + to_string(archived) + " outliers=" + to_string(stats.outliers));
    }
    if (lines.empty()) lines.push_back("RESULT groups=0");
    return successReply(lines);
}
