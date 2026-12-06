#include "app.hpp"
#include <algorithm>
using namespace std;

static bool rankLess(const Mission &mission, const Target &a, const Target &b) {
    int va = targetValue(mission, a);
    int vb = targetValue(mission, b);
    if (va != vb) {
        return va > vb;
    }
    if (a.pos != b.pos) {
        return a.pos < b.pos;
    }
    return a.tid < b.tid;
}

static vector<Target> ranked(const Mission &mission, int limit) {
    vector<Target> rows = aliveTargets(mission);
    sort(rows.begin(), rows.end(), [&mission](const Target &a, const Target &b) {
        return rankLess(mission, a, b);
    });
    if (limit < (int)rows.size()) {
        rows.resize((size_t)limit);
    }
    return rows;
}

bool rankLines(const Mission &mission, int limit, vector<string> &out) {
    out.clear();
    vector<Target> rows = ranked(mission, limit);
    out.push_back("count=" + to_string((int)rows.size()));
    int slot = 0;
    while (slot < (int)rows.size()) {
        const Target &t = rows[(size_t)slot];
        out.push_back("R " + to_string(slot + 1) + " " + t.tid + " " +
                      to_string(targetValue(mission, t)));
        slot += 1;
    }
    return true;
}

static bool bestTarget(const Mission &mission, Target &best) {
    vector<Target> rows = ranked(mission, 1);
    if (rows.empty()) {
        return false;
    }
    best = rows[0];
    return true;
}

string rankSummary(const Mission &mission) {
    Target best;
    if (!bestTarget(mission, best)) {
        return "OK BEST none remain=" + to_string((int)aliveTargets(mission).size());
    }
    return "OK BEST id=" + best.tid + " value=" + to_string(targetValue(mission, best)) +
           " remain=" + to_string((int)aliveTargets(mission).size());
}
