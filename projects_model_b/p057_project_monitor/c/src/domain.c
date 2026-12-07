#include "common.h"

const int64_t BUDGET_MAX = 1000000000000LL;
const int64_t DEADLINE_MAX = 100000;
const int64_t PROGRESS_MAX = 10000;
const int64_t RISK_CRITICAL = 7000;
const int64_t RISK_WATCH = 3500;

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int64_t dom_deadline_pressure(const Project *project) {
    if (project->progress >= PROGRESS_MAX) {
        return 0;
    }
    if (project->deadline <= 10) {
        return 2500;
    }
    if (project->deadline <= 30) {
        return 1200;
    }
    if (project->deadline <= 90) {
        return 500;
    }
    return 0;
}

int64_t dom_overspend_bp(const Project *project) {
    int64_t extra = project->spent - project->budget;
    if (extra <= 0) {
        return 0;
    }
    return (extra * 10000) / project->budget;
}

int64_t dom_risk(const Project *project) {
    int64_t deficit = PROGRESS_MAX - project->progress;
    int64_t budget_risk = dom_overspend_bp(project) / 2;
    if (budget_risk > 5000) {
        budget_risk = 5000;
    }
    int64_t raw = deficit / 2 + budget_risk + dom_deadline_pressure(project);
    if (project->progress >= PROGRESS_MAX && raw > 2500) {
        raw = 2500;
    }
    return dom_clamp(raw, 0, 10000);
}

const char *dom_status(const Project *project) {
    if (project->progress >= PROGRESS_MAX) {
        return "done";
    }
    int64_t risk = dom_risk(project);
    if (risk >= RISK_CRITICAL) {
        return "critical";
    }
    if (risk >= RISK_WATCH) {
        return "watch";
    }
    return "healthy";
}

Project dom_build(const char *ident, int64_t budget, int64_t deadline) {
    Project project;
    memset(&project, 0, sizeof(project));
    memcpy(project.ident, ident, strlen(ident) + 1);
    project.budget = budget;
    project.deadline = deadline;
    return project;
}

Project dom_apply_update(const Project *project, int64_t progress_delta,
                         int64_t spend_delta) {
    Project updated = *project;
    updated.progress = dom_clamp(project->progress + progress_delta, 0, PROGRESS_MAX);
    updated.spent = project->spent + spend_delta;
    if (updated.spent < 0) {
        updated.spent = 0;
    }
    return updated;
}
