#include "common.hpp"

using namespace std;
using namespace engine;

static i64 compute_median(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

static string format_report(i64 count, i64 budget_total, i64 budget_mean,
                            i64 progress_mean, i64 median, i64 risk_total,
                            i64 open_count, i64 hold_count, i64 done_count) {
    string line = "REPORT count=" + to_string(count);
    line += " budget_total=" + to_string(budget_total);
    line += " budget_mean=" + to_string(budget_mean);
    line += " progress_mean=" + to_string(progress_mean);
    line += " progress_median=" + to_string(median);
    line += " risk_total=" + to_string(risk_total);
    line += " status_open=" + to_string(open_count);
    line += " status_hold=" + to_string(hold_count);
    line += " status_done=" + to_string(done_count);
    return line;
}

vector<string> engine::build_report(const Registry &registry) {
    vector<Project> projects = registry.all_projects();
    i64 count = static_cast<i64>(projects.size());
    i64 budget_total = 0;
    i64 progress_total = 0;
    i64 risk_total = 0;
    vector<i64> progress_values;
    for (const Project &project : projects) {
        budget_total += project.budget;
        progress_total += project.progress;
        risk_total += risk_of(project);
        progress_values.push_back(project.progress);
    }
    i64 budget_mean = 0;
    i64 progress_mean = 0;
    if (count > 0) {
        budget_mean = budget_total / count;
        progress_mean = progress_total / count;
    }
    map<string, i64> counts = registry.status_counts();
    vector<string> lines;
    lines.push_back(format_report(count, budget_total, budget_mean, progress_mean,
                                  compute_median(progress_values), risk_total,
                                  counts[STATUS_OPEN], counts[STATUS_HOLD],
                                  counts[STATUS_DONE]));
    for (const Project &project : projects) {
        if (is_stalled(project)) {
            lines.push_back("ALERT id=" + project.pid + " reason=STALLED");
        }
    }
    return lines;
}
