#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

string modeStatsLine(const Store &store, int mode) {
    vector<Leg> legs = storeByMode(store, mode);
    long long count = static_cast<long long>(legs.size());
    long long sumDist = 0;
    long long sumDur = 0;
    for (const Leg &leg : legs) {
        sumDist += leg.dist;
        sumDur += leg.dur;
    }
    long long meanDur = count > 0 ? sumDur / count : 0;
    vector<long long> durations;
    for (const Leg &leg : legs) {
        durations.push_back(leg.dur);
    }
    sort(durations.begin(), durations.end());
    long long medianDur = count > 0 ? durations[static_cast<size_t>(count / 2)] : 0;
    return "S " + modeName(mode) + " " + to_string(count) + " " + to_string(sumDist) + " " + to_string(sumDur) + " " + to_string(meanDur) + " " + to_string(medianDur);
}

vector<string> statsLines(const Store &store) {
    vector<string> lines;
    long long totalCount = 0;
    long long totalDist = 0;
    long long totalDur = 0;
    for (int mode = 0; mode < MODE_COUNT; mode += 1) {
        lines.push_back(modeStatsLine(store, mode));
        for (const Leg &leg : storeByMode(store, mode)) {
            totalCount += 1;
            totalDist += leg.dist;
            totalDur += leg.dur;
        }
    }
    lines.push_back("TOTAL " + to_string(totalCount) + " " + to_string(totalDist) + " " + to_string(totalDur));
    return lines;
}
