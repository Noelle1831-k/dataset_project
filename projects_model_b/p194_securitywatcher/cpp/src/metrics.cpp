#include "common.hpp"

using namespace std;
using namespace engine;

Summary engine::evaluate_metrics(const vector<Entity> &entities) {
    Summary summary;
    summary.total = static_cast<i64>(entities.size());
    i64 risk_sum = 0;
    vector<int> risks;
    for (const Entity &entity : entities) {
        risk_sum += entity.risk;
        risks.push_back(entity.risk);
        if (entity.status == "active") {
            summary.active += 1;
            if (entity.risk >= kHighRisk) {
                summary.alerts += 1;
            }
        } else if (entity.status == "quarantined") {
            summary.quarantined += 1;
        } else {
            summary.removed += 1;
        }
    }
    sort(risks.begin(), risks.end());
    if (summary.total > 0) {
        summary.avg_bp = risk_sum * 100 / summary.total;
        i64 middle = summary.total / 2;
        if (summary.total % 2 == 1) {
            summary.median_bp = risks[static_cast<size_t>(middle)] * 100;
        } else {
            summary.median_bp =
                (risks[static_cast<size_t>(middle - 1)] +
                 risks[static_cast<size_t>(middle)]) * 50;
        }
        i64 rank = (9 * summary.total + 9) / 10;
        summary.p90 = risks[static_cast<size_t>(rank - 1)];
    }
    summary.health = 10000 - summary.avg_bp - 250 * summary.alerts;
    if (summary.health < 0) {
        summary.health = 0;
    }
    return summary;
}

string engine::format_report(const Summary &summary) {
    ostringstream line;
    line << "REPORT total=" << summary.total
         << " active=" << summary.active
         << " quarantined=" << summary.quarantined
         << " removed=" << summary.removed
         << " alerts=" << summary.alerts
         << " avg_bp=" << summary.avg_bp
         << " median_bp=" << summary.median_bp
         << " p90=" << summary.p90
         << " health=" << summary.health;
    return line.str();
}
