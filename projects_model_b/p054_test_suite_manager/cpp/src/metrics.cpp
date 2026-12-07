#include "common.hpp"

using namespace std;

namespace engine {

i64 mean(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 percentile(const vector<i64> &values, int pct) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 count = static_cast<i64>(ordered.size());
    i64 rank = (static_cast<i64>(pct) * count + 99) / 100 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= count) {
        rank = count - 1;
    }
    return ordered[static_cast<size_t>(rank)];
}

i64 average_score(const vector<TestCase> &cases) {
    if (cases.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const TestCase &item : cases) {
        total += item.score();
    }
    return total / static_cast<i64>(cases.size());
}

string format_summary(const string &suite, const vector<TestCase> &cases) {
    map<string, int> counts;
    for (const string &status : status_words()) {
        counts[status] = 0;
    }
    for (const TestCase &item : cases) {
        counts[item.status] += 1;
    }
    return "SUMMARY suite=" + suite + " taken=" + to_string(cases.size()) +
           " pass=" + to_string(counts["PASS"]) + " fail=" + to_string(counts["FAIL"]) +
           " skip=" + to_string(counts["SKIP"]) + " block=" + to_string(counts["BLOCK"]) +
           " pending=" + to_string(counts["PENDING"]) + " score=" + to_string(average_score(cases));
}

vector<string> format_report(const Registry &registry, const vector<SuiteRow> &ranking) {
    map<string, int> counts = registry.status_counts();
    vector<i64> durations;
    for (const TestCase &item : registry.all_cases()) {
        durations.push_back(item.duration_ms);
    }
    string head = "REPORT cases=" + to_string(registry.total()) + " suites=" +
                  to_string(ranking.size()) + " pass=" + to_string(counts["PASS"]) +
                  " fail=" + to_string(counts["FAIL"]) + " skip=" + to_string(counts["SKIP"]) +
                  " block=" + to_string(counts["BLOCK"]) + " pending=" +
                  to_string(counts["PENDING"]) + " mean=" + to_string(mean(durations)) +
                  " median=" + to_string(median(durations)) + " p95=" +
                  to_string(percentile(durations, 95)) + " score=" +
                  to_string(average_score(registry.all_cases()));
    vector<string> lines;
    lines.push_back(head);
    size_t limit = ranking.size() < 5 ? ranking.size() : 5;
    for (size_t i = 0; i < limit; ++i) {
        lines.push_back("SUITE " + ranking[i].name + " cases=" + to_string(ranking[i].count) +
                        " score=" + to_string(ranking[i].score));
    }
    return lines;
}

}  // namespace engine
