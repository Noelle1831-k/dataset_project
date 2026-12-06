#include "app.hpp"

using namespace std;

vector<long long> sorted_self_values(const Session &session) {
    vector<long long> values;
    for (map<int, Frame>::const_iterator it = session.frames.begin();
         it != session.frames.end(); ++it) {
        values.push_back(it->second.self_ms);
    }
    sort(values.begin(), values.end());
    return values;
}

long long median_lower(const vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t index = (values.size() - 1) / 2;
    return values[index];
}

vector<string> cmd_stats(map<string, Session> &sessions, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>(1, "ERR ARGS");
    }
    map<string, Session>::iterator it = sessions.find(tokens[1]);
    if (it == sessions.end()) {
        return vector<string>(1, "ERR NO_SESSION");
    }
    const Session &session = it->second;
    size_t count = frame_count(session);
    if (count == 0) {
        return vector<string>(1, "STATS 0 0 0 0 0 0 0 0");
    }
    long long total = 0;
    long long max_self = 0;
    int max_depth = 0;
    long long sum_mem = 0;
    long long sum_io = 0;
    for (map<int, Frame>::const_iterator frame_it = session.frames.begin();
         frame_it != session.frames.end(); ++frame_it) {
        const Frame &frame = frame_it->second;
        total += frame.self_ms;
        if (frame.self_ms > max_self) {
            max_self = frame.self_ms;
        }
        int depth = depth_of(session, frame.fid);
        if (depth > max_depth) {
            max_depth = depth;
        }
        sum_mem += frame.mem_kb;
        sum_io += frame.io_ops;
    }
    long long mean = total / static_cast<long long>(count);
    long long median = median_lower(sorted_self_values(session));
    vector<string> lines;
    lines.push_back("STATS " + to_string(count) + " " + to_string(total) + " " +
                    to_string(mean) + " " + to_string(median) + " " + to_string(max_self) +
                    " " + to_string(max_depth) + " " + to_string(sum_mem) + " " +
                    to_string(sum_io));
    return lines;
}

HotSpot find_hot(const Session &session) {
    HotSpot spot;
    spot.fid = -1;
    spot.value = 0;
    spot.depth = 0;
    for (map<int, Frame>::const_iterator it = session.frames.begin();
         it != session.frames.end(); ++it) {
        int fid = it->first;
        long long value = inclusive_ms(session, fid);
        if (spot.fid == -1) {
            spot.fid = fid;
            spot.value = value;
            spot.depth = depth_of(session, fid);
            continue;
        }
        if (value > spot.value) {
            spot.fid = fid;
            spot.value = value;
            spot.depth = depth_of(session, fid);
        }
    }
    return spot;
}

vector<string> cmd_hot(map<string, Session> &sessions, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>(1, "ERR ARGS");
    }
    map<string, Session>::iterator it = sessions.find(tokens[1]);
    if (it == sessions.end()) {
        return vector<string>(1, "ERR NO_SESSION");
    }
    HotSpot spot = find_hot(it->second);
    return vector<string>(1, "HOT " + to_string(spot.fid) + " " + to_string(spot.value) +
                             " " + to_string(spot.depth));
}
