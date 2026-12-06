#include "app.hpp"

Frame make_frame(int fid, int pid, const std::string &name, long long self_ms) {
    Frame frame;
    frame.fid = fid;
    frame.pid = pid;
    frame.name = name;
    frame.self_ms = self_ms;
    frame.cpu_ms = 0;
    frame.mem_kb = 0;
    frame.io_ops = 0;
    return frame;
}

Session new_session(const std::string &sid, const std::string &name) {
    Session session;
    session.sid = sid;
    session.name = name;
    return session;
}

std::size_t frame_count(const Session &session) {
    return session.frames.size();
}

std::vector<int> frame_ids(const Session &session) {
    std::vector<int> ids;
    for (std::map<int, Frame>::const_iterator it = session.frames.begin();
         it != session.frames.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

std::vector<int> children_of(const Session &session, int pid) {
    std::vector<int> kids;
    for (std::map<int, Frame>::const_iterator it = session.frames.begin();
         it != session.frames.end(); ++it) {
        if (it->second.pid == pid) {
            kids.push_back(it->first);
        }
    }
    return kids;
}

std::vector<int> subtree_ids(const Session &session, int fid) {
    std::vector<int> found;
    if (session.frames.find(fid) == session.frames.end()) {
        return found;
    }
    std::vector<int> queue;
    queue.push_back(fid);
    std::size_t head = 0;
    while (head < queue.size()) {
        int cur = queue[head];
        head += 1;
        found.push_back(cur);
        std::vector<int> kids = children_of(session, cur);
        for (std::size_t i = 0; i < kids.size(); i += 1) {
            queue.push_back(kids[i]);
        }
    }
    return found;
}

int depth_of(const Session &session, int fid) {
    int depth = 0;
    int cur = fid;
    int guard = 0;
    const int limit = static_cast<int>(session.frames.size()) + 1;
    while (cur != -1 && guard <= limit) {
        std::map<int, Frame>::const_iterator it = session.frames.find(cur);
        if (it == session.frames.end()) {
            break;
        }
        depth += 1;
        cur = it->second.pid;
        guard += 1;
    }
    return depth;
}

long long inclusive_ms(const Session &session, int fid) {
    long long total = 0;
    int cur = fid;
    int guard = 0;
    const int limit = static_cast<int>(session.frames.size()) + 1;
    while (cur != -1 && guard <= limit) {
        std::map<int, Frame>::const_iterator it = session.frames.find(cur);
        if (it == session.frames.end()) {
            break;
        }
        total += it->second.self_ms;
        cur = it->second.pid;
        guard += 1;
    }
    return total;
}

bool metric_value(const Session &session, const Frame &frame,
                  const std::string &metric, long long &value) {
    if (metric == "self") {
        value = frame.self_ms;
        return true;
    }
    if (metric == "cpu") {
        value = frame.cpu_ms;
        return true;
    }
    if (metric == "mem") {
        value = frame.mem_kb;
        return true;
    }
    if (metric == "io") {
        value = frame.io_ops;
        return true;
    }
    if (metric == "inclusive") {
        value = inclusive_ms(session, frame.fid);
        return true;
    }
    return false;
}
