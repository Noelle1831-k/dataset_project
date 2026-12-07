#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::floorDiv(i64 total, i64 divisor) {
    if (total >= 0) return total / divisor;
    return -((-total + divisor - 1) / divisor);
}

i64 engine::medianValue(vector<i64> values) {
    if (values.empty()) return -1;
    sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

i64 engine::percentile90(vector<i64> values) {
    if (values.empty()) return -1;
    sort(values.begin(), values.end());
    i64 index = static_cast<i64>((values.size() * 9 + 9) / 10) - 1;
    if (index < 0) index = 0;
    if (index >= static_cast<i64>(values.size())) index = static_cast<i64>(values.size()) - 1;
    return values[static_cast<size_t>(index)];
}

string engine::racerLine(const Racer &racer) {
    return "RACER id=" + racer.id + " car=" + carName(racer.car)
        + " status=" + statusName(racer.status) + " score=" + to_string(racer.score)
        + " penalty=" + to_string(racer.penalty) + " net=" + to_string(netOf(racer))
        + " best=" + to_string(racer.bestMs) + " runs=" + to_string(racer.runs);
}

string engine::inspectLine(const Racer &racer) {
    return "RACER id=" + racer.id + " car=" + carName(racer.car)
        + " pace=" + to_string(racer.pace) + " grip=" + to_string(racer.grip)
        + " status=" + statusName(racer.status) + " score=" + to_string(racer.score)
        + " penalty=" + to_string(racer.penalty) + " net=" + to_string(netOf(racer))
        + " best=" + to_string(racer.bestMs) + " runs=" + to_string(racer.runs);
}

vector<string> engine::renderFilter(const vector<Racer> &rows) {
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(rows.size()));
    for (const Racer &racer : rows) lines.push_back(racerLine(racer));
    return lines;
}

vector<string> engine::renderLeaderboard(Metric metric, const vector<LeaderRow> &rows) {
    vector<string> lines;
    lines.push_back("LEADERBOARD metric=" + metricName(metric)
                    + " count=" + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("RANK " + to_string(index + 1) + " id=" + rows[index].racer.id
                        + " value=" + to_string(rows[index].value));
    }
    return lines;
}

string engine::renderReport(const Repository &repository) {
    map<RacerStatus, int> counts = repository.statusCounts();
    vector<Racer> racers = repository.all();
    i64 totalNet = 0;
    for (const Racer &racer : racers) totalNet += netOf(racer);
    i64 average = racers.empty() ? 0 : floorDiv(totalNet, static_cast<i64>(racers.size()));
    vector<i64> bests;
    for (const Racer &racer : racers) {
        if (racer.runs > 0) bests.push_back(racer.bestMs);
    }
    return "REPORT total=" + to_string(racers.size())
        + " ready=" + to_string(counts[RacerStatus::Ready])
        + " raced=" + to_string(counts[RacerStatus::Raced])
        + " penalty=" + to_string(counts[RacerStatus::Penalty])
        + " banned=" + to_string(counts[RacerStatus::Banned])
        + " avg_net=" + to_string(average)
        + " median_best=" + to_string(medianValue(bests))
        + " p90_best=" + to_string(percentile90(bests))
        + " top_car=" + carOfField(repository);
}
