#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct Stats {
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 best = 0;
};

Stats summarize(vector<i64> values) {
    Stats stats;
    if (values.empty()) {
        return stats;
    }
    sort(values.begin(), values.end());
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    i64 count = static_cast<i64>(values.size());
    stats.mean = total / count;
    if (count % 2 == 1) {
        stats.median = values[static_cast<size_t>(count / 2)];
    } else {
        stats.median = (values[static_cast<size_t>(count / 2 - 1)] +
                        values[static_cast<size_t>(count / 2)]) / 2;
    }
    i64 index = ((count - 1) * 9) / 10;
    stats.p90 = values[static_cast<size_t>(index)];
    stats.best = values.back();
    return stats;
}
} // namespace

Reply engine::runReport(const Registry &registry, const vector<string> &tokens) {
    Args args;
    if (!parseArgs(tokens, 0, args) || !exactKeys(args, {"athlete"})) {
        return Reply{false, {"ERR SYNTAX"}};
    }
    string athleteId = args.at("athlete");
    if (!validToken(athleteId)) {
        return Reply{false, {"ERR ARG"}};
    }
    if (registry.getAthlete(athleteId) == nullptr) {
        return Reply{false, {"ERR NOT_FOUND"}};
    }
    vector<Record> records = registry.recordsFor(athleteId);
    Aggregate aggregate = registry.aggregate(athleteId);
    vector<i64> ratings;
    vector<i64> impacts;
    for (const Record &record : records) {
        ratings.push_back(record.rating);
        impacts.push_back(impact(record));
    }
    Stats rating = summarize(ratings);
    Stats score = summarize(impacts);
    i64 outliers = 0;
    for (i64 value : impacts) {
        if (value > 2 * score.mean) {
            ++outliers;
        }
    }
    vector<string> lines{
        "OK REPORT athlete=" + athleteId + " games=" + to_string(aggregate.games),
        "SUMMARY goals=" + to_string(aggregate.goals) + " assists=" +
            to_string(aggregate.assists) + " minutes=" + to_string(aggregate.minutes) +
            " score=" + to_string(aggregate.score),
        "METRIC rating mean=" + to_string(rating.mean) + " median=" +
            to_string(rating.median) + " p90=" + to_string(rating.p90) +
            " best=" + to_string(rating.best),
        "METRIC impact mean=" + to_string(score.mean) + " median=" +
            to_string(score.median) + " p90=" + to_string(score.p90) +
            " best=" + to_string(score.best),
        "FLAG outliers=" + to_string(outliers)
    };
    return Reply{true, lines};
}
