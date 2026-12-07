#include "app.hpp"

#include <algorithm>

using namespace std;

int medianOf(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> arr = values;
    sort(arr.begin(), arr.end());
    size_t n = arr.size();
    if (n % 2 == 1) {
        return arr[n / 2];
    }
    return (arr[n / 2 - 1] + arr[n / 2]) / 2;
}

vector<string> statsLines(const Store &store) {
    vector<Hero> arr = sortedHeroes(store);
    vector<string> lines;
    lines.push_back("STATS " + to_string(arr.size()));
    vector<int> counts = roleCounts(store);
    for (int r = 0; r < ROLE_COUNT; r += 1) {
        lines.push_back("ROLE " + string(ROLE_NAMES[r]) + " " + to_string(counts[r]));
    }
    int sumA = 0;
    int sumD = 0;
    int sumU = 0;
    vector<int> valsA;
    vector<int> valsD;
    vector<int> valsU;
    bool hasBest = false;
    Hero best;
    for (size_t i = 0; i < arr.size(); i += 1) {
        const Hero &hero = arr[i];
        sumA += hero.atk;
        sumD += hero.dfn;
        sumU += hero.util;
        valsA.push_back(hero.atk);
        valsD.push_back(hero.dfn);
        valsU.push_back(hero.util);
        if (!hasBest || heroTotal(hero) > heroTotal(best)) {
            hasBest = true;
            best = hero;
        }
    }
    int count = (int)arr.size();
    int avgA = 0;
    int avgD = 0;
    int avgU = 0;
    if (count > 0) {
        avgA = sumA / count;
        avgD = sumD / count;
        avgU = sumU / count;
    }
    lines.push_back("TOTAL " + to_string(sumA) + " " + to_string(sumD) +
                    " " + to_string(sumU));
    lines.push_back("AVG " + to_string(avgA) + " " + to_string(avgD) +
                    " " + to_string(avgU));
    lines.push_back("MEDIAN " + to_string(medianOf(valsA)) + " " +
                    to_string(medianOf(valsD)) + " " + to_string(medianOf(valsU)));
    if (!hasBest) {
        lines.push_back("BEST - 0");
    } else {
        lines.push_back("BEST " + best.hid + " " + to_string(heroTotal(best)));
    }
    return lines;
}

vector<string> evalLines(const Breakdown &info) {
    vector<string> lines;
    lines.push_back("EVAL " + to_string(info.score));
    lines.push_back("STAT " + to_string(info.stats));
    lines.push_back("COVER " + to_string(info.cover) + " " + to_string(info.distinct));
    lines.push_back("SYN " + to_string(info.synergy));
    lines.push_back("PENALTY " + to_string(info.penalty));
    return lines;
}
