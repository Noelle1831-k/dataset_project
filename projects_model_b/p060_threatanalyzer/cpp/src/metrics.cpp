#include "common.hpp"
using namespace std;
using namespace engine;

string engine::render_threat(const Threat &threat) {
    return "THREAT id=" + threat.id + " severity=" + to_string(threat.severity) +
           " confidence=" + to_string(threat.confidence) + " risk=" + to_string(threat.risk()) +
           " status=" + threat.status + " source=" + threat.source + " category=" + threat.category;
}

string engine::render_report(const Registry &registry, const Journal &journal) {
    vector<Threat> rows = registry.all();
    vector<i64> risks;
    for (const Threat &threat : rows) risks.push_back(threat.risk());
    sort(risks.begin(), risks.end());
    const size_t total = risks.size();
    i64 mean = 0, median = 0, p90 = 0, maximum = 0, sum = 0, alerts = 0;
    for (i64 value : risks) {
        sum += value;
        if (value >= kAlertRisk) ++alerts;
    }
    if (total > 0) {
        mean = sum / static_cast<i64>(total);
        median = risks[(total - 1) / 2];
        p90 = risks[(9 * total - 1) / 10];
        maximum = risks.back();
    }
    i64 open = 0, triage = 0, closed = 0;
    for (const Threat &threat : rows) {
        if (threat.status == "open") ++open;
        else if (threat.status == "triage") ++triage;
        else ++closed;
    }
    return "REPORT total=" + to_string(total) + " open=" + to_string(open) + " triage=" + to_string(triage) +
           " closed=" + to_string(closed) + " alerts=" + to_string(alerts) + " mean_risk=" + to_string(mean) +
           " median_risk=" + to_string(median) + " p90_risk=" + to_string(p90) + " max_risk=" + to_string(maximum) +
           " journal=" + to_string(journal.count());
}

string engine::render_rank(size_t position, const Threat &threat, i64 score) {
    return "RANK pos=" + to_string(position) + " id=" + threat.id + " score=" + to_string(score);
}
