#include "app.hpp"

Result handleAdd(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return makeErr("ARGS");
    }
    const std::string &name = tokens[1];
    if (!isToken(name)) {
        return makeErr("NAME");
    }
    int severity = 0;
    int duration = 0;
    if (!parseStrictInt(tokens[2], SEV_MIN, SEV_MAX, severity)) {
        return makeErr("RANGE");
    }
    if (!parseStrictInt(tokens[3], DUR_MIN, DUR_MAX, duration)) {
        return makeErr("RANGE");
    }
    if (!isToken(tokens[4])) {
        return makeErr("SYMPTOM");
    }
    if (storeNameTaken(store, name)) {
        return makeErr("DUP");
    }
    historyRecord(store, history, "ADD");
    int cid = store.nextId;
    store.nextId += 1;
    Condition cond;
    cond.id = cid;
    cond.name = name;
    cond.severity = severity;
    cond.duration = duration;
    cond.symptom = tokens[4];
    cond.status = "ACTIVE";
    storeInsert(store, cond);
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(cid));
    return makeOk(lines);
}

Result handleLog(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return makeErr("ARGS");
    }
    int cid = 0;
    if (!parsePositive(tokens[1], cid)) {
        return makeErr("ID");
    }
    Condition *cond = storeFind(store, cid);
    if (cond == NULL) {
        return makeErr("ID");
    }
    int severity = 0;
    int duration = 0;
    if (!parseStrictInt(tokens[2], SEV_MIN, SEV_MAX, severity)) {
        return makeErr("RANGE");
    }
    if (!parseStrictInt(tokens[3], DUR_MIN, DUR_MAX, duration)) {
        return makeErr("RANGE");
    }
    if (!isToken(tokens[4])) {
        return makeErr("SYMPTOM");
    }
    historyRecord(store, history, "LOG");
    LogEntry entry;
    entry.severity = severity;
    entry.duration = duration;
    entry.symptom = tokens[4];
    cond->logs.push_back(entry);
    if (cond->status == "ACTIVE") {
        cond->severity = severity;
        cond->duration = duration;
        cond->symptom = tokens[4];
    }
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(cid) + " " + std::to_string(cond->logs.size()));
    return makeOk(lines);
}

Result handleUpdate(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return makeErr("ARGS");
    }
    int cid = 0;
    if (!parsePositive(tokens[1], cid)) {
        return makeErr("ID");
    }
    Condition *cond = storeFind(store, cid);
    if (cond == NULL) {
        return makeErr("ID");
    }
    int severity = 0;
    int duration = 0;
    if (!parseStrictInt(tokens[2], SEV_MIN, SEV_MAX, severity)) {
        return makeErr("RANGE");
    }
    if (!parseStrictInt(tokens[3], DUR_MIN, DUR_MAX, duration)) {
        return makeErr("RANGE");
    }
    historyRecord(store, history, "UPDATE");
    cond->severity = severity;
    cond->duration = duration;
    if (cond->severity > SEV_MAX) {
        cond->severity = SEV_MAX;
    }
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(cid));
    return makeOk(lines);
}

Result handleResolve(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return makeErr("ARGS");
    }
    int cid = 0;
    if (!parsePositive(tokens[1], cid)) {
        return makeErr("ID");
    }
    Condition *cond = storeFind(store, cid);
    if (cond == NULL) {
        return makeErr("ID");
    }
    historyRecord(store, history, "RESOLVE");
    if (cond->status != "RESOLVED") {
        cond->status = "RESOLVED";
    }
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(cid));
    return makeOk(lines);
}

Result handleDel(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return makeErr("ARGS");
    }
    int cid = 0;
    if (!parsePositive(tokens[1], cid)) {
        return makeErr("ID");
    }
    Condition *cond = storeFind(store, cid);
    if (cond == NULL) {
        return makeErr("ID");
    }
    historyRecord(store, history, "DEL");
    storeRemove(store, cid);
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(cid));
    return makeOk(lines);
}
