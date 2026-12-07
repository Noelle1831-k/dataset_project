#include "app.hpp"

using namespace std;

long long metricOf(const Play &play, const string &mode) {
    if (mode == "SCORE") {
        return play.points * 10 - play.risk * 3;
    }
    if (mode == "RISK") {
        return play.risk;
    }
    return play.points;
}

static bool knownMode(const string &mode) {
    return mode == "POINTS" || mode == "SCORE" || mode == "RISK";
}

vector<string> doTop(const Store &st, const vector<string> &fields) {
    vector<string> lines;
    if (fields.size() != 3) {
        lines.push_back(errCode("SYNTAX"));
        return lines;
    }
    long long limit = 0;
    if (!parseStrictInt(fields[1], limit)) {
        lines.push_back(errCode("ARG"));
        return lines;
    }
    if (!inRange(limit, 1, 1000)) {
        lines.push_back(errCode("RANGE"));
        return lines;
    }
    string mode = upperToken(fields[2]);
    if (!knownMode(mode)) {
        lines.push_back(errCode("MODE"));
        return lines;
    }
    vector<Play> rows = st.plays;
    sort(rows.begin(), rows.end(), [&mode](const Play &a, const Play &b) {
        long long left = metricOf(a, mode);
        long long right = metricOf(b, mode);
        if (left != right) {
            if (mode == "RISK") {
                return left < right;
            }
            return left > right;
        }
        if (a.turn != b.turn) {
            return a.turn < b.turn;
        }
        return a.id < b.id;
    });
    if (limit < (long long)rows.size()) {
        rows.resize((size_t)limit);
    }
    lines.push_back("T " + to_string((long long)rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Play &play = rows[i];
        lines.push_back(to_string((long long)(i + 1)) + " " + play.id + " "
                        + play.name + " " + to_string(play.points) + " "
                        + to_string(play.risk) + " " + to_string(play.turn)
                        + " " + to_string(metricOf(play, mode)));
    }
    return lines;
}
