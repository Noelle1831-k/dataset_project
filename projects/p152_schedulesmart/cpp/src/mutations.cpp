#include "app.hpp"

std::vector<std::string> cmdAdd(Store &store, History &history, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 5) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!isValidId(args[0]) || !isValidName(args[1])) {
        out.push_back("ERR ARG");
        return out;
    }
    int dur = 0;
    int deadline = 0;
    int prio = 0;
    if (!parseStrictInt(args[2], dur)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!parseStrictInt(args[3], deadline) || !parseStrictInt(args[4], prio)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!inRange(dur, 1, 1440) || !inRange(deadline, 1, 365)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (!inRange(prio, 1, 5)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (storeIndexOf(store, args[0]) >= 0) {
        out.push_back("ERR DUP");
        return out;
    }
    if (storeIsFull(store)) {
        out.push_back("ERR FULL");
        return out;
    }
    historyRecord(history, store);
    storeAdd(store, args[0], args[1], dur, deadline, prio);
    std::string line = "ADD OK " + args[0] + " " + std::to_string(storeCount(store));
    out.push_back(line);
    return out;
}

std::vector<std::string> cmdUpdate(Store &store, History &history, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!isValidId(args[0])) {
        out.push_back("ERR ARG");
        return out;
    }
    std::string field = args[1];
    if (field != "dur" && field != "deadline" && field != "prio") {
        out.push_back("ERR ARG");
        return out;
    }
    int value = 0;
    if (!parseStrictInt(args[2], value)) {
        out.push_back("ERR ARG");
        return out;
    }
    int low = 1;
    int high = 5;
    if (field == "dur") {
        high = 1440;
    } else if (field == "deadline") {
        high = 365;
    }
    if (!inRange(value, low, high)) {
        out.push_back("ERR RANGE");
        return out;
    }
    Task *task = storeFind(store, args[0]);
    if (task == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    historyRecord(history, store);
    if (field == "dur") {
        task->dur = value;
    } else if (field == "deadline") {
        task->deadline = value;
    } else {
        task->prio = value;
    }
    std::string line = "UPD OK " + args[0] + " " + std::to_string(storeCount(store));
    out.push_back(line);
    return out;
}

std::vector<std::string> cmdDelete(Store &store, History &history, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!isValidId(args[0])) {
        out.push_back("ERR ARG");
        return out;
    }
    int position = storeIndexOf(store, args[0]);
    if (position < 0) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    historyRecord(history, store);
    storeRemoveAt(store, position);
    std::string line = "DEL OK " + args[0] + " " + std::to_string(storeCount(store));
    out.push_back(line);
    return out;
}

std::vector<std::string> cmdUndo(Store &store, History &history, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 0) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!historyUndo(history, store)) {
        out.push_back("ERR NO_HISTORY");
        return out;
    }
    out.push_back("UNDO OK " + std::to_string(storeCount(store)));
    return out;
}
