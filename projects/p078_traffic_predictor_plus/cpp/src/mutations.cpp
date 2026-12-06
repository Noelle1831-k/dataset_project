#include "app.hpp"

std::string cmdAdd(Store &store, UndoStack &undo,
                   const std::vector<std::string> &tokens) {
    if (!checkArity(tokens, 6)) {
        return "ERR ARG";
    }
    const std::string &sid = tokens[1];
    const std::string &src = tokens[2];
    const std::string &dst = tokens[3];
    if (!validId(sid) || !validId(src) || !validId(dst)) {
        return "ERR BADID";
    }
    int length = 0;
    int capacity = 0;
    if (!parseBounded(tokens[4], 1, 1000000, length) ||
        !parseBounded(tokens[5], 1, 1000000, capacity)) {
        return "ERR RANGE";
    }
    if (store.has(sid)) {
        return "ERR DUP";
    }
    if (store.full()) {
        return "ERR CAP";
    }
    Segment segment(sid, src, dst, length, capacity);
    undo.push(store);
    store.insert(segment);
    return "OK ADD " + sid;
}

std::string cmdObs(Store &store, UndoStack &undo,
                   const std::vector<std::string> &tokens) {
    if (!checkArity(tokens, 4)) {
        return "ERR ARG";
    }
    const std::string &sid = tokens[1];
    if (!validId(sid)) {
        return "ERR BADID";
    }
    Segment *segment = store.get(sid);
    if (segment == nullptr) {
        return "ERR NOID";
    }
    int hour = 0;
    int flow = 0;
    if (!parseBounded(tokens[2], 0, 23, hour) ||
        !parseBounded(tokens[3], 0, 100000, flow)) {
        return "ERR RANGE";
    }
    undo.push(store);
    segment->addObservation(hour, flow);
    store.obsTotal += 1;
    return "OK OBS " + sid;
}

std::string cmdInc(Store &store, UndoStack &undo,
                   const std::vector<std::string> &tokens) {
    if (!checkArity(tokens, 4)) {
        return "ERR ARG";
    }
    const std::string &sid = tokens[1];
    if (!validId(sid)) {
        return "ERR BADID";
    }
    Segment *segment = store.get(sid);
    if (segment == nullptr) {
        return "ERR NOID";
    }
    int hour = 0;
    int severity = 0;
    if (!parseBounded(tokens[2], 0, 23, hour) ||
        !parseBounded(tokens[3], 1, 5, severity)) {
        return "ERR RANGE";
    }
    if (static_cast<int>(segment->incidents.size()) >= MAX_INCIDENTS) {
        return "ERR CAP";
    }
    Incident incident;
    incident.hour = hour;
    incident.severity = severity;
    undo.push(store);
    segment = store.get(sid);
    segment->incidents.push_back(incident);
    store.incTotal += 1;
    return "OK INC " + sid;
}
