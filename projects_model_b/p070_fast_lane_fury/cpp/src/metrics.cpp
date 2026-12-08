#include "common.hpp"

using namespace std;
using namespace engine;

MetricsSummary engine::met_calculate(const vector<Racer>& racers) {
    MetricsSummary summary;
    vector<i64> values;
    for (const Racer& racer : racers) values.push_back(racer.points);
    sort(values.begin(), values.end());
    summary.count = static_cast<i64>(values.size());
    if (summary.count == 0) return summary;
    i64 total = 0;
    for (i64 value : values) total += value;
    summary.mean_x10 = total * 10 / summary.count;
    summary.median = values[static_cast<size_t>((summary.count - 1) / 2)];
    i64 p90_index = ((9 * summary.count + 9) / 10) - 1;
    p90_index = max<i64>(0, min<i64>(summary.count - 1, p90_index));
    summary.p90 = values[static_cast<size_t>(p90_index)];
    for (i64 value : values) {
        if (value * summary.count > 2 * total) summary.outliers += 1;
    }
    const Racer* leader = nullptr;
    for (const Racer& racer : racers) {
        if (leader == nullptr || racer.points > leader->points ||
            (racer.points == leader->points && racer.ident < leader->ident)) {
            leader = &racer;
        }
    }
    summary.top = leader->ident;
    return summary;
}

string engine::met_render_row(const Racer& racer) {
    ostringstream output;
    output << "ROW id=" << racer.ident << " car=" << racer.car << " speed=" << racer.speed
           << " grip=" << racer.grip << " runs=" << racer.runs << " points=" << racer.points
           << " best=" << racer.best << " status=" << dom_status_for(racer.points);
    return output.str();
}

vector<string> engine::met_render_report(const MetricsSummary& summary, i64 total_runs,
                                         i64 total_points) {
    return {
        "RACERS " + to_string(summary.count),
        "RUNS " + to_string(total_runs),
        "POINTS " + to_string(total_points),
        "MEAN_X10 " + to_string(summary.mean_x10),
        "MEDIAN " + to_string(summary.median),
        "P90 " + to_string(summary.p90),
        "OUTLIERS " + to_string(summary.outliers),
        "TOP " + summary.top,
        "END",
    };
}
