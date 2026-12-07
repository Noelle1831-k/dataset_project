#include "common.hpp"

using namespace std;

namespace engine {

namespace {

i64 total_of(const Project &project) {
    return dom_estimate(project).total;
}

bool matches(const Project &project, const Fields &filters) {
    const i64 total = total_of(project);
    if (filters.values.count("status") != 0) {
        if (dom_status_for(total) != filters.values.at("status")) {
            return false;
        }
    }
    if (filters.values.count("min_total") != 0 &&
        total < stoll(filters.values.at("min_total"))) {
        return false;
    }
    if (filters.values.count("max_total") != 0 &&
        total > stoll(filters.values.at("max_total"))) {
        return false;
    }
    if (filters.values.count("min_team") != 0 &&
        project.team < stoll(filters.values.at("min_team"))) {
        return false;
    }
    if (filters.values.count("max_team") != 0 &&
        project.team > stoll(filters.values.at("max_team"))) {
        return false;
    }
    return true;
}

}  // namespace

vector<string> srch_filter(const vector<Project> &projects,
                           const Fields &filters) {
    vector<Project> selected;
    for (const Project &project : projects) {
        if (matches(project, filters)) {
            selected.push_back(project);
        }
    }
    sort(selected.begin(), selected.end(),
         [](const Project &left, const Project &right) {
             return left.ident < right.ident;
         });
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(selected.size()));
    for (const Project &project : selected) {
        lines.push_back("ITEM id=" + project.ident + " total=" +
                        to_string(total_of(project)) + " status=" +
                        dom_status_for(total_of(project)));
    }
    return lines;
}

vector<string> srch_leaderboard(const vector<Project> &projects, i64 limit) {
    vector<Project> ranked = projects;
    sort(ranked.begin(), ranked.end(),
         [](const Project &left, const Project &right) {
             const i64 left_total = total_of(left);
             const i64 right_total = total_of(right);
             if (left_total != right_total) {
                 return left_total > right_total;
             }
             return left.ident < right.ident;
         });
    const size_t chosen = static_cast<size_t>(
        min<i64>(limit, static_cast<i64>(ranked.size())));
    vector<string> lines;
    lines.push_back("OK LEADERBOARD count=" + to_string(chosen));
    for (size_t index = 0; index < chosen; ++index) {
        const Project &project = ranked[index];
        lines.push_back("RANK " + to_string(index + 1) + " id=" + project.ident +
                        " total=" + to_string(total_of(project)));
    }
    return lines;
}

}  // namespace engine
