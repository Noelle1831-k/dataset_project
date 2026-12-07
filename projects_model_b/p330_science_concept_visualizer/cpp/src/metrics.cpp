#include "common.hpp"

using namespace std;
using namespace engine;

ReportSummary engine::score_summary(const vector<i64> &scores) {
    ReportSummary summary;
    summary.count = scores.size();
    if (scores.empty()) return summary;
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 score : ordered) total += score;
    summary.mean = total / static_cast<i64>(ordered.size());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        summary.median = ordered[middle];
    } else {
        summary.median = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    size_t p90_index = (ordered.size() * 9 + 9) / 10 - 1;
    if (p90_index >= ordered.size()) p90_index = ordered.size() - 1;
    summary.p90 = ordered[p90_index];
    summary.maximum = ordered.back();
    summary.minimum = ordered.front();
    return summary;
}

ReportSummary engine::build_report(const Registry &registry) {
    vector<i64> scores;
    for (const Concept &item : registry.all_items()) scores.push_back(item.score());
    ReportSummary summary = score_summary(scores);
    summary.fields = registry.field_count();
    return summary;
}

string engine::format_concept(const Concept &concept) {
    return "CONCEPT " + concept.concept_id + " " + concept.field_name + " "
        + to_string(concept.difficulty) + " " + to_string(concept.depth) + " "
        + to_string(concept.score()) + " " + concept.title;
}

string engine::format_report(const ReportSummary &summary) {
    return "REPORT count=" + to_string(summary.count)
        + " fields=" + to_string(summary.fields)
        + " avgScore=" + to_string(summary.mean)
        + " medianScore=" + to_string(summary.median)
        + " p90Score=" + to_string(summary.p90)
        + " maxScore=" + to_string(summary.maximum)
        + " minScore=" + to_string(summary.minimum);
}
