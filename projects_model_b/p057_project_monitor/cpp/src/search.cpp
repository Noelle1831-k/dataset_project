#include "common.hpp"
using namespace std;

namespace engine {

static bool compareId(const Project &left, const Project &right) {
    return left.ident < right.ident;
}

FilterSpec parseFilter(const vector<string> &tokens) {
    if (tokens.size() > 6) {
        fail("FILTER_ARG");
    }
    vector<string> allowed = {"status", "min_progress", "max_spend",
                              "sort", "desc", "top"};
    map<string, string> pairs = decodePairs(tokens, allowed);
    FilterSpec spec;
    if (pairs.count("status") != 0) {
        spec.status = decodeEnum(pairs["status"], {"healthy", "watch", "critical", "done"});
    }
    if (pairs.count("min_progress") != 0) {
        spec.minProgress = decodeInt(pairs["min_progress"], 0, PROGRESS_MAX);
    }
    if (pairs.count("max_spend") != 0) {
        spec.maxSpend = decodeInt(pairs["max_spend"], 0, 1000000000000000LL);
    }
    if (pairs.count("sort") != 0) {
        spec.sort = decodeEnum(pairs["sort"], {"id", "progress", "spend", "risk"});
    }
    if (pairs.count("desc") != 0) {
        spec.desc = decodeInt(pairs["desc"], 0, 1) == 1;
    }
    if (pairs.count("top") != 0) {
        spec.top = static_cast<int>(decodeInt(pairs["top"], 1, 200));
    }
    return spec;
}

i64 metricValue(const Project &project, const string &metric) {
    if (metric == "progress") {
        return project.progress;
    }
    if (metric == "spend") {
        return project.spent;
    }
    if (metric == "risk") {
        return riskScore(project);
    }
    return 0;
}

vector<Project> filterProjects(const vector<Project> &projects, const FilterSpec &spec) {
    vector<Project> selected;
    for (const Project &project : projects) {
        if (spec.status.has_value() && deriveStatus(project) != spec.status.value()) {
            continue;
        }
        if (project.progress < spec.minProgress || project.spent > spec.maxSpend) {
            continue;
        }
        selected.push_back(project);
    }
    stable_sort(selected.begin(), selected.end(), compareId);
    if (spec.sort == "id") {
        if (spec.desc) {
            reverse(selected.begin(), selected.end());
        }
    } else {
        stable_sort(selected.begin(), selected.end(),
                    [&spec](const Project &left, const Project &right) {
                        i64 lhs = metricValue(left, spec.sort);
                        i64 rhs = metricValue(right, spec.sort);
                        return spec.desc ? lhs > rhs : lhs < rhs;
                    });
    }
    if (static_cast<int>(selected.size()) > spec.top) {
        selected.resize(static_cast<size_t>(spec.top));
    }
    return selected;
}

vector<Project> leaderboard(const vector<Project> &projects, const string &metric,
                            int top) {
    vector<Project> ranked = projects;
    stable_sort(ranked.begin(), ranked.end(), compareId);
    stable_sort(ranked.begin(), ranked.end(),
                [&metric](const Project &left, const Project &right) {
                    return metricValue(left, metric) > metricValue(right, metric);
                });
    if (static_cast<int>(ranked.size()) > top) {
        ranked.resize(static_cast<size_t>(top));
    }
    return ranked;
}

}  // namespace engine
