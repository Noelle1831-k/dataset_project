#include "common.hpp"

using namespace std;
using namespace engine;

string engine::format_job(const Job &job) {
    return "JOB id=" + job.id + " lang=" + job.lang + " status=" + job.status +
           " progress=" + progress_text(job) + " quality=" + to_string(job.quality) +
           " score=" + to_string(score_of(job));
}

i64 engine::mean_int(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::median_int(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 engine::percentile_int(const vector<i64> &values, int percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t index = (ordered.size() - 1) * static_cast<size_t>(percent) / 100;
    return ordered[index];
}

vector<string> engine::evaluate_metrics(Registry &registry) {
    vector<Job> jobs = registry.values();
    vector<i64> qualities;
    vector<i64> scores;
    for (const Job &job : jobs) {
        qualities.push_back(job.quality);
        scores.push_back(score_of(job));
    }
    const pair<i64, i64> totals = registry.totals();
    const i64 coverage = totals.first == 0 ? 0 : totals.second * 10000 / totals.first;
    const i64 median = median_int(qualities);
    i64 outliers = 0;
    for (i64 value : qualities) {
        if (value > median + 2500) {
            outliers += 1;
        }
    }
    const map<string, i64> counts = registry.status_counts();
    const string report = "REPORT jobs=" + to_string(jobs.size()) +
        " active=" + to_string(counts.at(ACTIVE)) +
        " finalized=" + to_string(counts.at(FINALIZED)) +
        " coverage_bps=" + to_string(coverage) +
        " avg_quality=" + to_string(mean_int(qualities)) +
        " median_quality=" + to_string(median) +
        " p90_quality=" + to_string(percentile_int(qualities, 90)) +
        " mean_score=" + to_string(mean_int(scores)) +
        " outliers=" + to_string(outliers);
    sort(jobs.begin(), jobs.end(), [](const Job &left, const Job &right) {
        const i64 left_score = score_of(left);
        const i64 right_score = score_of(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.id < right.id;
    });
    string top = "TOP id=NONE score=0";
    if (!jobs.empty()) {
        top = "TOP id=" + jobs.front().id + " score=" + to_string(score_of(jobs.front()));
    }
    return {report, top};
}
