#include "app.hpp"

using namespace std;

bool queryMatches(const Play &play, long long low, long long high,
                  long long maxRisk) {
    if (play.points < low) {
        return false;
    }
    if (play.points > high) {
        return false;
    }
    if (play.risk > maxRisk) {
        return false;
    }
    return true;
}

static bool byIdLess(const Play &a, const Play &b) {
    return a.id < b.id;
}

vector<string> doQuery(const Store &st, const vector<string> &fields) {
    vector<string> lines;
    if (fields.size() != 4) {
        lines.push_back(errCode("SYNTAX"));
        return lines;
    }
    long long low = 0;
    if (!parseStrictInt(fields[1], low)) {
        lines.push_back(errCode("ARG"));
        return lines;
    }
    long long high = 0;
    if (!parseStrictInt(fields[2], high)) {
        lines.push_back(errCode("ARG"));
        return lines;
    }
    long long maxRisk = 0;
    if (!parseStrictInt(fields[3], maxRisk)) {
        lines.push_back(errCode("ARG"));
        return lines;
    }
    if (!inRange(low, -MAX_POINTS, MAX_POINTS)) {
        lines.push_back(errCode("RANGE"));
        return lines;
    }
    if (!inRange(high, -MAX_POINTS, MAX_POINTS)) {
        lines.push_back(errCode("RANGE"));
        return lines;
    }
    if (!inRange(maxRisk, 0, MAX_RISK)) {
        lines.push_back(errCode("RANGE"));
        return lines;
    }
    vector<Play> rows;
    for (const Play &play : st.plays) {
        if (queryMatches(play, low, high, maxRisk)) {
            rows.push_back(play);
        }
    }
    sort(rows.begin(), rows.end(), byIdLess);
    lines.push_back("Q " + to_string((long long)rows.size()));
    for (const Play &play : rows) {
        lines.push_back(play.id + " " + play.name + " "
                        + to_string(play.points) + " "
                        + to_string(play.risk) + " "
                        + to_string(play.turn));
    }
    return lines;
}
