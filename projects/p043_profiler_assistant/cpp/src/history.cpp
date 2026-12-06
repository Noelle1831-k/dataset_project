#include "app.hpp"

using namespace std;

void record_frame(Session &session, int fid) {
    Action action;
    action.kind = "FRAME";
    action.fid = fid;
    action.cpu = 0;
    action.mem = 0;
    action.io_ops = 0;
    action.root = fid;
    session.undo.push_back(action);
}

void record_rec(Session &session, int fid, long long cpu, long long mem, long long io_ops) {
    Action action;
    action.kind = "REC";
    action.fid = fid;
    action.cpu = cpu;
    action.mem = mem;
    action.io_ops = io_ops;
    action.root = fid;
    session.undo.push_back(action);
}

void record_del(Session &session, const vector<Frame> &copies, int root) {
    Action action;
    action.kind = "DEL";
    action.fid = root;
    action.cpu = 0;
    action.mem = 0;
    action.io_ops = 0;
    action.root = root;
    action.frames = copies;
    session.undo.push_back(action);
}

static void undo_frame(Session &session, const Action &action) {
    session.frames.erase(action.fid);
}

static void undo_rec(Session &session, const Action &action) {
    map<int, Frame>::iterator it = session.frames.find(action.fid);
    if (it == session.frames.end()) {
        return;
    }
    it->second.cpu_ms = action.cpu;
    it->second.mem_kb = action.mem;
    it->second.io_ops = action.io_ops;
}

static void undo_del(Session &session, const Action &action) {
    for (size_t i = 0; i < action.frames.size(); i += 1) {
        const Frame &copy = action.frames[i];
        session.frames[copy.fid] = copy;
    }
}

string undo_last(Session &session) {
    if (session.undo.empty()) {
        return "";
    }
    Action action = session.undo.back();
    session.undo.pop_back();
    string kind = action.kind;
    if (kind == "FRAME") {
        undo_frame(session, action);
    } else if (kind == "REC") {
        undo_rec(session, action);
    } else if (kind == "DEL") {
        undo_del(session, action);
    } else {
        return "";
    }
    return kind;
}

vector<string> cmd_undo(map<string, Session> &sessions, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>(1, "ERR ARGS");
    }
    map<string, Session>::iterator it = sessions.find(tokens[1]);
    if (it == sessions.end()) {
        return vector<string>(1, "ERR NO_SESSION");
    }
    string kind = undo_last(it->second);
    if (kind.empty()) {
        return vector<string>(1, "ERR EMPTY_UNDO");
    }
    return vector<string>(1, "OK UNDO " + kind);
}
