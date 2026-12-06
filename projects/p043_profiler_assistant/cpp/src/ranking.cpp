#include "app.hpp"

using namespace std;

static bool known_metric(const string &metric) {
    static const char *names[5] = {"self", "cpu", "mem", "io", "inclusive"};
    for (int i = 0; i < 5; i += 1) {
        if (metric == names[i]) {
            return true;
        }
    }
    return false;
}

bool rank_rows(const Session &session, const string &metric, long long limit,
               vector<pair<long long, int> > &rows) {
    if (!known_metric(metric)) {
        return false;
    }
    rows.clear();
    for (map<int, Frame>::const_iterator it = session.frames.begin();
         it != session.frames.end(); ++it) {
        long long value = 0;
        if (!metric_value(session, it->second, metric, value)) {
            return false;
        }
        rows.push_back(make_pair(value, it->first));
    }
    sort(rows.begin(), rows.end(), [](const pair<long long, int> &left,
                                      const pair<long long, int> &right) {
        if (left.first != right.first) {
            return left.first > right.first;
        }
        return left.second < right.second;
    });
    if (limit < static_cast<long long>(rows.size())) {
        rows.resize(static_cast<size_t>(limit));
    }
    return true;
}

vector<string> cmd_rank(map<string, Session> &sessions, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return vector<string>(1, "ERR ARGS");
    }
    string sid;
    long long limit = 0;
    if (!parse_ident(tokens[1], sid) || !parse_int(tokens[2], 1, 1000, limit)) {
        return vector<string>(1, "ERR ARGS");
    }
    const string metric = tokens[3];
    if (!known_metric(metric)) {
        return vector<string>(1, "ERR METRIC");
    }
    map<string, Session>::iterator it = sessions.find(sid);
    if (it == sessions.end()) {
        return vector<string>(1, "ERR NO_SESSION");
    }
    vector<pair<long long, int> > rows;
    if (!rank_rows(it->second, metric, limit, rows)) {
        return vector<string>(1, "ERR METRIC");
    }
    vector<string> lines;
    lines.push_back("RANK " + metric);
    size_t pos = 0;
    while (pos < rows.size()) {
        lines.push_back("R " + to_string(pos + 1) + " " + to_string(rows[pos].second) +
                        " " + to_string(rows[pos].first));
        pos += 1;
    }
    return lines;
}
