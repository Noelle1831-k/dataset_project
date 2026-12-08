#include "common.hpp"
#include <set>
using namespace std;
using namespace engine;

Metrics engine::evaluate_metrics(const vector<Threat> &items) {
    if (items.empty()) return Metrics{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    vector<i64> risks;
    risks.reserve(items.size());
    i64 active = 0;
    i64 threats = 0;
    i64 high = 0;
    set<string> zones;
    for (const Threat &item : items) {
        risks.push_back(item.risk);
        if (!item.quarantined) ++active;
        threats += item.threats;
        if (item.risk >= 8000) ++high;
        zones.insert(item.zone);
    }
    sort(risks.begin(), risks.end());
    const i64 total = static_cast<i64>(items.size());
    i64 median = risks[risks.size() / 2];
    if (total % 2 == 0) {
        median = (risks[risks.size() / 2 - 1] + median) / 2;
    }
    i64 sum = 0;
    for (i64 value : risks) sum += value;
    return Metrics{total,
                   active,
                   total - active,
                   sum / total,
                   median,
                   risks[static_cast<size_t>((9 * (total - 1)) / 10)],
                   risks.front(),
                   risks.back(),
                   threats,
                   high,
                   static_cast<i64>(zones.size())};
}

string engine::render_row(const Threat &item) {
    return "ROW " + item.id + " " + item.zone + " " +
           to_string(item.risk) + " " + to_string(item.threats) + " " +
           status_token(item);
}

string engine::render_rank(int position, const Threat &item) {
    return "RANK " + to_string(position) + " " + item.id + " " +
           to_string(item.risk) + " " + to_string(item.threats);
}

vector<string> engine::render_report(const Metrics &data) {
    return {"REPORT total=" + to_string(data.total) +
                " active=" + to_string(data.active) +
                " quarantined=" + to_string(data.quarantined),
            "RISK avg=" + to_string(data.avg) +
                " median=" + to_string(data.median) +
                " p90=" + to_string(data.p90) +
                " min=" + to_string(data.min) +
                " max=" + to_string(data.max),
            "THREATS total=" + to_string(data.threats) +
                " high=" + to_string(data.high) +
                " zones=" + to_string(data.zones)};
}
