#include "common.hpp"
using namespace std;

namespace engine {

i64 clampValue(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

i64 deadlinePressure(const Project &project) {
    if (project.progress >= PROGRESS_MAX) {
        return 0;
    }
    if (project.deadline <= 10) {
        return 2500;
    }
    if (project.deadline <= 30) {
        return 1200;
    }
    if (project.deadline <= 90) {
        return 500;
    }
    return 0;
}

i64 overspendBp(const Project &project) {
    i64 extra = project.spent - project.budget;
    if (extra <= 0) {
        return 0;
    }
    return (extra * 10000) / project.budget;
}

i64 riskScore(const Project &project) {
    i64 deficit = PROGRESS_MAX - project.progress;
    i64 budgetRisk = min<i64>(5000, overspendBp(project) / 2);
    i64 raw = deficit / 2 + budgetRisk + deadlinePressure(project);
    if (project.progress >= PROGRESS_MAX) {
        raw = min<i64>(raw, 2500);
    }
    return clampValue(raw, 0, 10000);
}

string deriveStatus(const Project &project) {
    if (project.progress >= PROGRESS_MAX) {
        return "done";
    }
    i64 risk = riskScore(project);
    if (risk >= RISK_CRITICAL) {
        return "critical";
    }
    if (risk >= RISK_WATCH) {
        return "watch";
    }
    return "healthy";
}

Project buildProject(const string &ident, i64 budget, i64 deadline) {
    Project project;
    project.ident = ident;
    project.budget = budget;
    project.deadline = deadline;
    return project;
}

Project applyUpdate(const Project &project, i64 progressDelta, i64 spendDelta) {
    Project updated = project;
    updated.progress = clampValue(project.progress + progressDelta, 0, PROGRESS_MAX);
    updated.spent = max<i64>(0, project.spent + spendDelta);
    return updated;
}

}  // namespace engine
