#include "common.hpp"
using namespace std;

namespace engine {

static i64 integerMean(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

static i64 integerMedian(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static i64 nearestRankP90(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t index = ((values.size() - 1) * 9) / 10;
    return values[index];
}

Summary calculate(const vector<Project> &projects) {
    Summary summary;
    if (projects.empty()) {
        return summary;
    }
    vector<i64> progress;
    for (const Project &project : projects) {
        progress.push_back(project.progress);
        summary.budget += project.budget;
        summary.spent += project.spent;
        i64 risk = riskScore(project);
        summary.riskMean += risk;
        if (risk >= RISK_CRITICAL) {
            summary.outliers += 1;
        }
        if (project.progress >= PROGRESS_MAX) {
            summary.done += 1;
        }
        if (deriveStatus(project) == "critical") {
            summary.critical += 1;
        }
    }
    sort(progress.begin(), progress.end());
    summary.count = static_cast<i64>(projects.size());
    summary.utilization = summary.budget == 0 ? 0 : (summary.spent * 10000) / summary.budget;
    summary.avgProgress = integerMean(progress);
    summary.medianProgress = integerMedian(progress);
    summary.p90Progress = nearestRankP90(progress);
    summary.riskMean /= summary.count;
    return summary;
}

string renderReport(const vector<Project> &projects) {
    Summary summary = calculate(projects);
    return "OK REPORT count=" + to_string(summary.count) +
           " total_budget=" + to_string(summary.budget) +
           " total_spent=" + to_string(summary.spent) +
           " utilization_bp=" + to_string(summary.utilization) +
           " avg_progress=" + to_string(summary.avgProgress) +
           " median_progress=" + to_string(summary.medianProgress) +
           " p90_progress=" + to_string(summary.p90Progress) +
           " risk_mean=" + to_string(summary.riskMean) +
           " outliers=" + to_string(summary.outliers) +
           " done=" + to_string(summary.done) +
           " critical=" + to_string(summary.critical);
}

string renderProject(const Project &project) {
    return "PROJECT id=" + project.ident + " status=" + deriveStatus(project) +
           " budget=" + to_string(project.budget) +
           " deadline=" + to_string(project.deadline) +
           " progress=" + to_string(project.progress) +
           " spent=" + to_string(project.spent) +
           " risk=" + to_string(riskScore(project));
}

}  // namespace engine
