#include "app.hpp"

#include <algorithm>
#include <map>
#include <set>

using namespace std;

int medianBeats(const Store &store) {
    if (store.steps.empty()) {
        return 0;
    }
    vector<int> values;
    for (const Step &step : store.steps) {
        values.push_back(step.beats);
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

string dominantQuality(const Store &store) {
    map<string, int> counts;
    for (const Step &step : store.steps) {
        counts[step.quality] += 1;
    }
    string bestName = "none";
    int bestCount = 0;
    for (const pair<const string, int> &entry : counts) {
        if (entry.second > bestCount) {
            bestName = entry.first;
            bestCount = entry.second;
        }
    }
    return bestName;
}

int distinctRoots(const Store &store) {
    set<int> seen;
    for (const Step &step : store.steps) {
        seen.insert(step.root);
    }
    return static_cast<int>(seen.size());
}

vector<string> stats(Store &store, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR ARGS"};
    }
    int count = static_cast<int>(store.steps.size());
    int beats = beatsTotal(store);
    int velocity = 0;
    for (const Step &step : store.steps) {
        velocity += step.velocity;
    }
    int millis = beats * 60000 / store.bpm;
    int meanBeats = count > 0 ? beats / count : 0;
    int meanVelocity = count > 0 ? velocity / count : 0;
    string line = "STATS count=" + to_string(count) + " beats=" + to_string(beats) +
                  " ms=" + to_string(millis) + " mean_beats=" + to_string(meanBeats) +
                  " median_beats=" + to_string(medianBeats(store)) +
                  " mean_vel=" + to_string(meanVelocity) +
                  " roots=" + to_string(distinctRoots(store)) +
                  " top_quality=" + dominantQuality(store) +
                  " shift=" + to_string(store.shift);
    return {line};
}
