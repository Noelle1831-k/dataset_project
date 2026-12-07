#include "common.hpp"

using namespace std;
using namespace engine;

static const vector<string> SORT_KEYS = {"id", "budget", "progress", "due", "risk"};
static const i64 MAX_LIMIT = 1000;

static bool match_project(const Project &project, const string &status,
                          const string &owner, bool has_min, i64 min_budget,
                          bool has_max, i64 max_progress) {
    if (!status.empty() && project.status != status) {
        return false;
    }
    if (!owner.empty() && project.owner != owner) {
        return false;
    }
    if (has_min && project.budget < min_budget) {
        return false;
    }
    if (has_max && project.progress > max_progress) {
        return false;
    }
    return true;
}

static vector<Project> sort_projects(vector<Project> items, const string &key,
                                     bool descending) {
    stable_sort(items.begin(), items.end(),
                [](const Project &left, const Project &right) { return left.pid < right.pid; });
    if (key == "budget") {
        stable_sort(items.begin(), items.end(), [descending](const Project &left, const Project &right) {
            return descending ? left.budget > right.budget : left.budget < right.budget;
        });
    } else if (key == "progress") {
        stable_sort(items.begin(), items.end(), [descending](const Project &left, const Project &right) {
            return descending ? left.progress > right.progress : left.progress < right.progress;
        });
    } else if (key == "due") {
        stable_sort(items.begin(), items.end(), [descending](const Project &left, const Project &right) {
            return descending ? left.due > right.due : left.due < right.due;
        });
    } else if (key == "risk") {
        stable_sort(items.begin(), items.end(), [descending](const Project &left, const Project &right) {
            i64 left_risk = risk_of(left);
            i64 right_risk = risk_of(right);
            return descending ? left_risk > right_risk : left_risk < right_risk;
        });
    } else if (descending) {
        stable_sort(items.begin(), items.end(),
                    [](const Project &left, const Project &right) { return left.pid > right.pid; });
    }
    return items;
}

Outcome engine::apply_filter(const Registry &registry,
                             const map<string, string> &args) {
    string error = require_keys(args, {},
                                {"status", "owner", "min_budget", "max_progress",
                                 "sort", "order", "limit"});
    if (!error.empty()) {
        return {error, {}};
    }
    string status;
    if (args.count("status") > 0) {
        status = args.at("status");
        if (!status_valid(status)) {
            return {"BAD_STATUS", {}};
        }
    }
    string owner;
    if (args.count("owner") > 0 && !parse_word(args.at("owner"), 32, owner)) {
        return {"BAD_OWNER", {}};
    }
    bool has_min = args.count("min_budget") > 0;
    i64 min_budget = 0;
    if (has_min && !parse_int(args.at("min_budget"), 0, MAX_BUDGET, min_budget)) {
        return {"BAD_BUDGET", {}};
    }
    bool has_max = args.count("max_progress") > 0;
    i64 max_progress = 0;
    if (has_max && !parse_int(args.at("max_progress"), 0, MAX_PROGRESS, max_progress)) {
        return {"BAD_PROGRESS", {}};
    }
    string sort_key = args.count("sort") > 0 ? args.at("sort") : "id";
    bool known = false;
    for (const string &candidate : SORT_KEYS) {
        if (candidate == sort_key) {
            known = true;
            break;
        }
    }
    if (!known) {
        return {"BAD_SORT", {}};
    }
    string order = args.count("order") > 0 ? args.at("order") : "asc";
    if (order != "asc" && order != "desc") {
        return {"BAD_ORDER", {}};
    }
    i64 limit = MAX_LIMIT;
    if (args.count("limit") > 0 && !parse_int(args.at("limit"), 0, MAX_LIMIT, limit)) {
        return {"BAD_LIMIT", {}};
    }
    vector<Project> selected;
    for (const Project &project : registry.all_projects()) {
        if (match_project(project, status, owner, has_min, min_budget, has_max, max_progress)) {
            selected.push_back(project);
        }
    }
    vector<Project> ranked = sort_projects(selected, sort_key, order == "desc");
    if (ranked.size() > static_cast<size_t>(limit)) {
        ranked.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    lines.push_back("COUNT n=" + to_string(ranked.size()));
    for (const Project &project : ranked) {
        lines.push_back(render_project(project));
    }
    return {"", lines};
}
