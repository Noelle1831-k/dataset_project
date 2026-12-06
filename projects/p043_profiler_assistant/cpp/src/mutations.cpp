#include "app.hpp"

using namespace std;

static const long long FID_LO = 0;
static const long long FID_HI = 1000000;
static const long long SELF_HI = 100000;
static const long long CPU_HI = 100000;
static const long long MEM_HI = 1000000;
static const long long IO_HI = 100000;

vector<string> cmd_open(map<string, Session> &sessions, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>(1, "ERR ARGS");
    }
    string sid;
    string name;
    if (!parse_ident(tokens[1], sid) || !parse_ident(tokens[2], name)) {
        return vector<string>(1, "ERR ARGS");
    }
    if (sessions.find(sid) != sessions.end()) {
        return vector<string>(1, "ERR EXISTS");
    }
    sessions.insert(make_pair(sid, new_session(sid, name)));
    return vector<string>(1, "OK OPEN " + sid + " " + name);
}

vector<string> cmd_frame(map<string, Session> &sessions, const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return vector<string>(1, "ERR ARGS");
    }
    string sid;
    string name;
    long long fid_raw = 0;
    long long pid_raw = 0;
    long long self_ms = 0;
    if (!parse_ident(tokens[1], sid) || !parse_int(tokens[2], FID_LO, FID_HI, fid_raw) ||
        !parse_int(tokens[3], -1, FID_HI, pid_raw) || !parse_ident(tokens[4], name) ||
        !parse_int(tokens[5], 0, SELF_HI, self_ms)) {
        return vector<string>(1, "ERR ARGS");
    }
    map<string, Session>::iterator it = sessions.find(sid);
    if (it == sessions.end()) {
        return vector<string>(1, "ERR NO_SESSION");
    }
    int fid = static_cast<int>(fid_raw);
    int pid = static_cast<int>(pid_raw);
    if (it->second.frames.find(fid) != it->second.frames.end()) {
        return vector<string>(1, "ERR DUP_FRAME");
    }
    if (pid != -1 && it->second.frames.find(pid) == it->second.frames.end()) {
        return vector<string>(1, "ERR NO_PARENT");
    }
    it->second.frames.insert(make_pair(fid, make_frame(fid, pid, name, self_ms)));
    record_frame(it->second, fid);
    return vector<string>(1, "OK FRAME " + to_string(fid));
}

vector<string> cmd_rec(map<string, Session> &sessions, const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return vector<string>(1, "ERR ARGS");
    }
    string sid;
    long long fid_raw = 0;
    long long cpu = 0;
    long long mem = 0;
    long long io_ops = 0;
    if (!parse_ident(tokens[1], sid) || !parse_int(tokens[2], FID_LO, FID_HI, fid_raw) ||
        !parse_int(tokens[3], 0, CPU_HI, cpu) || !parse_int(tokens[4], 0, MEM_HI, mem) ||
        !parse_int(tokens[5], 0, IO_HI, io_ops)) {
        return vector<string>(1, "ERR ARGS");
    }
    map<string, Session>::iterator it = sessions.find(sid);
    if (it == sessions.end()) {
        return vector<string>(1, "ERR NO_SESSION");
    }
    int fid = static_cast<int>(fid_raw);
    map<int, Frame>::iterator frame_it = it->second.frames.find(fid);
    if (frame_it == it->second.frames.end()) {
        return vector<string>(1, "ERR NO_FRAME");
    }
    Frame &frame = frame_it->second;
    record_rec(it->second, fid, frame.cpu_ms, frame.mem_kb, frame.io_ops);
    frame.cpu_ms += cpu;
    frame.mem_kb += mem;
    frame.io_ops += io_ops;
    return vector<string>(1, "OK REC " + to_string(fid) + " " + to_string(frame.cpu_ms));
}

vector<string> cmd_del(map<string, Session> &sessions, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>(1, "ERR ARGS");
    }
    string sid;
    long long fid_raw = 0;
    if (!parse_ident(tokens[1], sid) || !parse_int(tokens[2], FID_LO, FID_HI, fid_raw)) {
        return vector<string>(1, "ERR ARGS");
    }
    map<string, Session>::iterator it = sessions.find(sid);
    if (it == sessions.end()) {
        return vector<string>(1, "ERR NO_SESSION");
    }
    int fid = static_cast<int>(fid_raw);
    if (it->second.frames.find(fid) == it->second.frames.end()) {
        return vector<string>(1, "ERR NO_FRAME");
    }
    vector<int> doomed = subtree_ids(it->second, fid);
    vector<Frame> copies;
    for (size_t i = 0; i < doomed.size(); i += 1) {
        copies.push_back(it->second.frames.find(doomed[i])->second);
    }
    record_del(it->second, copies, fid);
    for (size_t i = 0; i < doomed.size(); i += 1) {
        it->second.frames.erase(doomed[i]);
    }
    return vector<string>(1, "OK DEL " + to_string(doomed.size()));
}
