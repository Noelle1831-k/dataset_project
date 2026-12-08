#include "common.hpp"
using namespace std;
using namespace engine;

Stats engine::summarize(vector<i64> scores) {
    sort(scores.begin(), scores.end());
    Stats stats;
    stats.count = static_cast<i64>(scores.size());
    if (scores.empty()) return stats;
    i64 total = 0;
    for (i64 value : scores) total += value;
    const i64 middle = stats.count / 2;
    if (stats.count % 2 == 1) {
        stats.median = scores[static_cast<size_t>(middle)];
    } else {
        stats.median = (scores[static_cast<size_t>(middle - 1)] +
                        scores[static_cast<size_t>(middle)]) / 2;
    }
    const i64 rank = (90 * stats.count + 99) / 100;
    stats.p90 = scores[static_cast<size_t>(rank - 1)];
    stats.mean = total / stats.count;
    stats.min = scores.front();
    stats.max = scores.back();
    return stats;
}

OperationResult engine::render_report(const Registry& registry, const vector<Field>& fields) {
    require_keys(fields, {"id"});
    OperationResult result;
    const string* raw_id = find_value(fields, "id");
    if (raw_id != nullptr) {
        const string qid = parse_id(*raw_id);
        const auto quest = registry.get(qid);
        if (!quest) throw EngineError(Status::NotFound);
        result.lines.push_back("OK REPORT id=" + qid + " score=" + to_string(quest->score) +
                               " grade=" + quest->grade + " power=" + to_string(quest->power) +
                               " skill=" + to_string(quest->skill) + " time=" +
                               to_string(quest->time) + " tier=" + to_string(quest->tier));
        return result;
    }
    vector<i64> scores;
    for (const Quest& quest : registry.all()) scores.push_back(quest.score);
    const Stats stats = summarize(scores);
    result.lines.push_back("OK REPORT count=" + to_string(stats.count) + " mean=" +
                           to_string(stats.mean) + " median=" + to_string(stats.median) +
                           " p90=" + to_string(stats.p90) + " min=" + to_string(stats.min) +
                           " max=" + to_string(stats.max));
    return result;
}
