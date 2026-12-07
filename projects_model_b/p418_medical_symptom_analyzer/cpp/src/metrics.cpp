#include "common.hpp"

using namespace std;
using namespace engine;

Summary engine::evaluateMetrics(const Registry& registry) {
    Summary summary;
    vector<Condition> values = registry.values();
    int count = static_cast<int>(values.size());
    summary.count = count;
    if (count == 0) return summary;
    vector<int> acuities;
    for (size_t i = 0; i < values.size(); ++i) acuities.push_back(values[i].acuity);
    sort(acuities.begin(), acuities.end());
    int total = 0;
    for (size_t i = 0; i < acuities.size(); ++i) total += acuities[i];
    summary.mean = total / count;
    summary.median = acuities[(count - 1) / 2];
    int p90Index = (count * 900) / 1000;
    if (p90Index > count - 1) p90Index = count - 1;
    summary.p90 = acuities[p90Index];
    for (size_t i = 0; i < acuities.size(); ++i) {
        int acuity = acuities[i];
        if (acuity * 2 < summary.mean || acuity * 2 > summary.mean * 3) {
            summary.outliers += 1;
        }
    }
    for (size_t i = 0; i < values.size(); ++i) {
        if (conditionRisk(values[i]) >= 6000) summary.highRisk += 1;
    }
    summary.symptoms = static_cast<int>(registry.symptomUnion().size());
    return summary;
}

string engine::renderReport(const Summary& summary) {
    ostringstream out;
    out << "REPORT count=" << summary.count
        << " mean_acuity=" << summary.mean
        << " median_acuity=" << summary.median
        << " p90_acuity=" << summary.p90
        << " outliers=" << summary.outliers
        << " symptoms=" << summary.symptoms
        << " high_risk=" << summary.highRisk;
    return out.str();
}

vector<string> engine::buildReport(const Registry& registry) {
    Summary summary = evaluateMetrics(registry);
    return {renderReport(summary)};
}
