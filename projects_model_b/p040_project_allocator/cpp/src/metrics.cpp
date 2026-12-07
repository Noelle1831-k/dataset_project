#include "common.hpp"

using namespace std;

namespace engine {
namespace {
struct Score {
    i64 completion = 0;
    i64 utilization = 0;
    i64 budget_bp = 0;
    i64 deadline_bp = 0;
    i64 final_score = 0;
    string rating = "D";
};

Score met_score(const State &state, i64 done, i64 total) {
    const Project &project = state.project;
    Score score;
    score.completion = total > 0 ? done * 10000 / total : 0;
    i64 skill_total = 0;
    i64 used = 0;
    for (const auto &entry : state.roles) {
        skill_total += entry.second.skill;
        used += entry.second.worked;
    }
    i64 capacity = skill_total * project.elapsed;
    score.utilization = capacity > 0 ? used * 10000 / capacity : 0;
    score.budget_bp = max<i64>(0, project.budget - project.spent) * 10000 /
                      project.budget;
    i64 overrun = max<i64>(0, project.elapsed - project.deadline);
    score.deadline_bp = max<i64>(0, 10000 - overrun * 1000);
    score.final_score = (4500 * score.completion + 2500 * score.utilization +
                         2000 * score.budget_bp + 1000 * score.deadline_bp) /
                        10000;
    if (score.final_score >= 9000) {
        score.rating = "S";
    } else if (score.final_score >= 8000) {
        score.rating = "A";
    } else if (score.final_score >= 7000) {
        score.rating = "B";
    } else if (score.final_score >= 6000) {
        score.rating = "C";
    }
    return score;
}
} // namespace

i64 met_mean(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 met_median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 met_percentile(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = static_cast<size_t>(((ordered.size() - 1) * percent) / 100);
    return ordered[index];
}

i64 met_outliers(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 threshold = met_mean(values) * 2;
    i64 count = 0;
    for (i64 value : values) {
        if (value > threshold) {
            count += 1;
        }
    }
    return count;
}

vector<string> met_report(const State &state) {
    const Project &project = state.project;
    i64 total = static_cast<i64>(state.tasks.size());
    i64 done = 0;
    i64 late = 0;
    i64 blocked = 0;
    vector<i64> efforts;
    vector<i64> remainings;
    vector<i64> priorities;
    for (const auto &entry : state.tasks) {
        const Task &task = entry.second;
        string status = dom_task_status(task, state.tasks, project.elapsed,
                                        project.deadline);
        if (status == "done") {
            done += 1;
        }
        if (!task.done && project.elapsed >= project.deadline) {
            late += 1;
        }
        if (!task.done && !task.dep.empty()) {
            auto dep = state.tasks.find(task.dep);
            if (dep == state.tasks.end() || !dep->second.done) {
                blocked += 1;
            }
        }
        efforts.push_back(task.effort);
        remainings.push_back(task.remaining);
        priorities.push_back(task.priority);
    }
    Score score = met_score(state, done, total);
    i64 skill_total = 0;
    i64 used = 0;
    for (const auto &entry : state.roles) {
        skill_total += entry.second.skill;
        used += entry.second.worked;
    }
    i64 capacity = skill_total * project.elapsed;
    vector<string> lines;
    ostringstream report;
    report << "OK REPORT tasks=" << total << " done=" << done
           << " late=" << late << " blocked=" << blocked;
    lines.push_back(report.str());
    ostringstream work;
    work << "WORK capacity=" << capacity << " used=" << used
         << " utilization_bp=" << score.utilization;
    lines.push_back(work.str());
    ostringstream fin;
    fin << "FIN budget=" << project.budget << " spent=" << project.spent
        << " budget_bp=" << score.budget_bp << " deadline=" << project.deadline
        << " elapsed=" << project.elapsed << " deadline_bp=" << score.deadline_bp;
    lines.push_back(fin.str());
    ostringstream final_line;
    final_line << "SCORE completion_bp=" << score.completion
               << " final=" << score.final_score << " rating=" << score.rating;
    lines.push_back(final_line.str());
    ostringstream stats;
    stats << "STATS mean_effort=" << met_mean(efforts)
          << " median_remaining=" << met_median(remainings)
          << " p90_priority=" << met_percentile(priorities, 90)
          << " outliers=" << met_outliers(efforts);
    lines.push_back(stats.str());
    for (const auto &entry : state.roles) {
        const Role &role = entry.second;
        ostringstream role_line;
        role_line << "ROLE name=" << role.name << " skill=" << role.skill
                  << " rate=" << role.rate << " worked=" << role.worked;
        lines.push_back(role_line.str());
    }
    lines.push_back("END");
    return lines;
}

} // namespace engine
