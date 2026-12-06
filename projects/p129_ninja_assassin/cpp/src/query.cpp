#include "app.hpp"
#include <algorithm>
using namespace std;

static bool corridorLess(const Target &a, const Target &b) {
    if (a.pos != b.pos) {
        return a.pos < b.pos;
    }
    return a.tid < b.tid;
}

static bool idLess(const Target &a, const Target &b) {
    return a.tid < b.tid;
}

static bool inReach(const Mission &mission, const Target &target) {
    int dist = mission.pos - target.pos;
    if (dist < 0) {
        dist = -dist;
    }
    return dist <= MAX_REACH;
}

static void listing(const Mission &mission, const vector<Target> &rows, vector<string> &out) {
    out.push_back("count=" + to_string((int)rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Target &t = rows[i];
        out.push_back("T " + t.tid + " " + to_string(t.pos) + " " + to_string(t.pri) + " " +
                      to_string(t.armor) + " " + to_string(targetValue(mission, t)));
    }
}

static void queryTargets(const Mission &mission, vector<string> &out) {
    vector<Target> rows = aliveTargets(mission);
    sort(rows.begin(), rows.end(), corridorLess);
    listing(mission, rows, out);
}

static void queryReach(const Mission &mission, vector<string> &out) {
    vector<Target> rows = aliveTargets(mission);
    vector<Target> near;
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (inReach(mission, rows[i])) {
            near.push_back(rows[i]);
        }
    }
    sort(near.begin(), near.end(), corridorLess);
    listing(mission, near, out);
}

static void queryDead(const Mission &mission, vector<string> &out) {
    vector<Target> rows = deadTargets(mission);
    sort(rows.begin(), rows.end(), idLess);
    listing(mission, rows, out);
}

bool dispatchQuery(const Mission &mission, const string &sub, vector<string> &out) {
    out.clear();
    if (sub == "targets") {
        queryTargets(mission, out);
        return true;
    }
    if (sub == "reach") {
        queryReach(mission, out);
        return true;
    }
    if (sub == "dead") {
        queryDead(mission, out);
        return true;
    }
    if (sub == "pos") {
        out.push_back("pos=" + to_string(mission.pos));
        return true;
    }
    if (sub == "tiles") {
        out.push_back("tiles=" + to_string(mission.tiles));
        return true;
    }
    return false;
}
