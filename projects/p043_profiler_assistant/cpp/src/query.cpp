#include "app.hpp"

using namespace std;

static const long long SELF_HI = 100000;

vector<Frame> select_by_self(const Session &session, long long lo, long long hi) {
    vector<Frame> rows;
    for (map<int, Frame>::const_iterator it = session.frames.begin();
         it != session.frames.end(); ++it) {
        const Frame &frame = it->second;
        if (frame.self_ms < lo) {
            continue;
        }
        if (frame.self_ms > hi) {
            continue;
        }
        rows.push_back(frame);
    }
    sort(rows.begin(), rows.end(), [](const Frame &left, const Frame &right) {
        if (left.self_ms != right.self_ms) {
            return left.self_ms > right.self_ms;
        }
        return left.fid < right.fid;
    });
    return rows;
}

string format_frame(const Frame &frame) {
    return "F " + to_string(frame.fid) + " " + to_string(frame.pid) + " " + frame.name +
           " " + to_string(frame.self_ms) + " " + to_string(frame.cpu_ms) + " " +
           to_string(frame.mem_kb) + " " + to_string(frame.io_ops);
}

vector<string> cmd_list(map<string, Session> &sessions, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return vector<string>(1, "ERR ARGS");
    }
    string sid;
    long long lo = 0;
    long long hi = 0;
    if (!parse_ident(tokens[1], sid) || !bounded_pair(tokens[2], tokens[3], 0, SELF_HI, lo, hi)) {
        return vector<string>(1, "ERR ARGS");
    }
    map<string, Session>::iterator it = sessions.find(sid);
    if (it == sessions.end()) {
        return vector<string>(1, "ERR NO_SESSION");
    }
    vector<Frame> rows = select_by_self(it->second, lo, hi);
    vector<string> lines;
    lines.push_back("LIST " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(format_frame(rows[i]));
    }
    return lines;
}
