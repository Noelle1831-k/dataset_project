#include "app.hpp"

std::string applySetday(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR E_ARG";
    }
    int work = 0;
    int brk = 0;
    bool okWork = toInt(args[0], work);
    bool okBrk = toInt(args[1], brk);
    if (!okWork || !okBrk) {
        return "ERR E_ARG";
    }
    if (work < 0 || brk < 0 || brk > work) {
        return "ERR E_RANGE";
    }
    hist.push("SETDAY", store);
    store.work = work;
    store.brk = brk;
    store.applied += 1;
    return "OK " + std::to_string(work) + " " + std::to_string(brk);
}

std::string applyAdd(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() < 4 || args.size() > 5) {
        return "ERR E_ARG";
    }
    int tid = 0;
    if (!parsePositive(args[0], tid)) {
        return "ERR E_ARG";
    }
    const std::string name = args[1];
    if (!validName(name)) {
        return "ERR E_ARG";
    }
    int dur = 0;
    int prio = 0;
    bool okDur = toInt(args[2], dur);
    bool okPrio = parseRange(args[3], 1, 9, prio);
    if (!okDur || !okPrio) {
        return "ERR E_ARG";
    }
    int fixed = 0;
    if (args.size() == 5) {
        if (!parseFlag(args[4], fixed)) {
            return "ERR E_ARG";
        }
    }
    if (dur <= 0 || dur > store.work) {
        return "ERR E_RANGE";
    }
    if (store.has(tid)) {
        return "ERR E_DUP";
    }
    if (store.size() >= store.limit) {
        return "ERR E_FULL";
    }
    Task task;
    task.tid = tid;
    task.name = name;
    task.dur = dur;
    task.prio = prio;
    task.fixed = fixed;
    hist.push("ADD", store);
    if (!store.insert(task)) {
        return "ERR E_FULL";
    }
    store.applied += 1;
    return "OK " + std::to_string(tid);
}

std::string applyUpd(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR E_ARG";
    }
    int tid = 0;
    int dur = 0;
    int prio = 0;
    if (!parsePositive(args[0], tid)) {
        return "ERR E_ARG";
    }
    if (!toInt(args[1], dur)) {
        return "ERR E_ARG";
    }
    if (!parseRange(args[2], 1, 9, prio)) {
        return "ERR E_ARG";
    }
    Task *task = store.find(tid);
    if (task == nullptr) {
        return "ERR E_NOID";
    }
    if (dur <= 0 || dur > store.work) {
        return "ERR E_RANGE";
    }
    hist.push("UPD", store);
    task->dur = dur;
    task->prio = prio;
    store.applied += 1;
    return "OK " + std::to_string(tid);
}

std::string applyDel(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR E_ARG";
    }
    int tid = 0;
    if (!parsePositive(args[0], tid)) {
        return "ERR E_ARG";
    }
    if (!store.has(tid)) {
        return "ERR E_NOID";
    }
    hist.push("DEL", store);
    store.remove(tid);
    store.applied += 1;
    return "OK " + std::to_string(tid);
}

std::string dispatchMutation(Store &store, History &hist, const std::string &cmd,
                             const std::vector<std::string> &args) {
    if (cmd == "SETDAY") {
        return applySetday(store, hist, args);
    }
    if (cmd == "ADD") {
        return applyAdd(store, hist, args);
    }
    if (cmd == "UPD") {
        return applyUpd(store, hist, args);
    }
    if (cmd == "DEL") {
        return applyDel(store, hist, args);
    }
    return "";
}

bool isMutation(const std::string &cmd) {
    return cmd == "SETDAY" || cmd == "ADD" || cmd == "UPD" || cmd == "DEL";
}
