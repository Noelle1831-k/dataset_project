#include "app.hpp"

#include <algorithm>

using namespace std;

static int medianValue(const vector<int> &ordered) {
    int count = static_cast<int>(ordered.size());
    if (count == 0) {
        return 0;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return ordered[mid - 1];
}

vector<string> statsLines(const Match &match) {
    int plays = match.plays;
    int points = playPoints(match);
    int fouls = match.fouls;
    vector<int> ordered = match.playLog;
    sort(ordered.begin(), ordered.end());
    int peak = ordered.empty() ? 0 : ordered.back();
    int mean = plays > 0 ? points / plays : 0;
    int median = medianValue(ordered);
    int denom = plays + fouls;
    int rate = denom > 0 ? (fouls * 10000) / denom : 0;
    string line = "STATS plays=" + to_string(plays) + " points=" + to_string(points) +
                  " fouls=" + to_string(fouls) + " mean=" + to_string(mean) +
                  " median=" + to_string(median) + " max=" + to_string(peak) +
                  " foul_bps=" + to_string(rate);
    return {line};
}
