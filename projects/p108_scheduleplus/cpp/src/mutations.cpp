#include "app.hpp"

static std::vector<std::string> fail(const std::string &code) {
    std::vector<std::string> out;
    out.push_back(code);
    return out;
}

static std::vector<std::string> succeed(const std::string &line) {
    std::vector<std::string> out;
    out.push_back(line);
    return out;
}

std::vector<std::string> doAdd(TaskStore &store, HistoryStack &hist, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return fail("ERR ARG");
    }
    const std::string &tid = args[0];
    if (!checkId(tid) || !checkTitle(args[1])) {
        return fail("ERR ARG");
    }
    int prio = 0;
    int start = 0;
    int dur = 0;
    if (!parseIntStrict(args[2], prio) || !parseIntStrict(args[3], start) || !parseIntStrict(args[4], dur)) {
        return fail("ERR PARSE");
    }
    if (!checkPriority(prio) || !checkSlot(start, dur)) {
        return fail("ERR RANGE");
    }
    if (store.has(tid)) {
        return fail("ERR DUP");
    }
    Task task;
    task.id = tid;
    task.title = args[1];
    task.priority = prio;
    task.start = start;
    task.duration = dur;
    store.put(task);
    hist.push("ADD", task);
    return succeed("OK ADD " + tid);
}

std::vector<std::string> doUpdate(TaskStore &store, HistoryStack &hist, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return fail("ERR ARG");
    }
    const std::string &tid = args[0];
    if (!checkId(tid)) {
        return fail("ERR ARG");
    }
    int prio = 0;
    int start = 0;
    int dur = 0;
    if (!parseIntStrict(args[1], prio) || !parseIntStrict(args[2], start) || !parseIntStrict(args[3], dur)) {
        return fail("ERR PARSE");
    }
    if (!checkPriority(prio) || !checkSlot(start, dur)) {
        return fail("ERR RANGE");
    }
    const Task *old = store.get(tid);
    if (old == NULL) {
        return fail("ERR NOENT");
    }
    Task saved = *old;
    hist.push("UPDATE", saved);
    Task fresh;
    fresh.id = tid;
    fresh.title = saved.title;
    fresh.priority = prio;
    fresh.start = start;
    fresh.duration = dur;
    store.put(fresh);
    return succeed("OK UPDATE " + tid);
}

std::vector<std::string> doDelete(TaskStore &store, HistoryStack &hist, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return fail("ERR ARG");
    }
    const std::string &tid = args[0];
    if (!checkId(tid)) {
        return fail("ERR ARG");
    }
    const Task *task = store.get(tid);
    if (task == NULL) {
        return fail("ERR NOENT");
    }
    hist.push("DEL", *task);
    store.remove(tid);
    return succeed("OK DEL " + tid);
}

std::vector<std::string> doUndo(TaskStore &store, HistoryStack &hist) {
    if (hist.empty()) {
        return fail("ERR STATE");
    }
    HistoryRecord rec = hist.pop();
    if (rec.op == "ADD") {
        store.remove(rec.task.id);
    } else {
        store.put(rec.task);
    }
    return succeed("OK UNDO " + rec.task.id + " " + rec.op);
}
