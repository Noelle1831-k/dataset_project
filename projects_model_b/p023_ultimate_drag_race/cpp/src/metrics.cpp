#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::meanTicks(const vector<Racer>& racers) {
    if (racers.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const Racer& racer : racers) {
        total += racer.best;
    }
    return total / static_cast<i64>(racers.size());
}

i64 engine::medianTicks(const vector<Racer>& racers) {
    if (racers.empty()) {
        return 0;
    }
    vector<i64> times;
    for (const Racer& racer : racers) {
        times.push_back(racer.best);
    }
    sort(times.begin(), times.end());
    size_t middle = times.size() / 2;
    if (times.size() % 2 == 1) {
        return times[middle];
    }
    return (times[middle - 1] + times[middle]) / 2;
}

string engine::summary(const vector<Racer>& racers) {
    return "LEADERBOARD count=" + to_string(static_cast<i64>(racers.size())) +
           " mean_ticks=" + to_string(meanTicks(racers)) +
           " median_ticks=" + to_string(medianTicks(racers));
}

vector<string> engine::rankLines(const vector<Racer>& racers) {
    vector<string> lines;
    for (size_t index = 0; index < racers.size(); index += 1) {
        const Racer& racer = racers[index];
        lines.push_back("RANK " + to_string(static_cast<i64>(index) + 1) +
                        " id=" + racer.ident +
                        " best=" + to_string(racer.best) +
                        " score=" + to_string(racer.bestScore) +
                        " runs=" + to_string(racer.totalRuns));
    }
    return lines;
}
