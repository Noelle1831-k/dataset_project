#include "app.hpp"

static bool matchPriority(const Task &task, int value) {
    return task.prio == value;
}

static bool matchMinDur(const Task &task, int value) {
    return task.dur >= value;
}

static bool matchName(const Task &task, const std::string &prefix) {
    if ((int)prefix.size() > (int)task.name.size()) {
        return false;
    }
    for (int i = 0; i < (int)prefix.size(); i++) {
        if (task.name[i] != prefix[i]) {
            return false;
        }
    }
    return true;
}

static std::vector<Task> collect(Store &store, const std::string &mode,
                                 const std::string &arg, bool &ok) {
    std::vector<Task> rows;
    ok = true;
    std::vector<int> ids = store.idsSorted();
    if (mode == "P") {
        int val = 0;
        if (!toInt(arg, val) || val < 1 || val > 9) {
            ok = false;
            return rows;
        }
        for (int i = 0; i < (int)ids.size(); i++) {
            Task *task = store.find(ids[i]);
            if (task != nullptr && matchPriority(*task, val)) {
                rows.push_back(*task);
            }
        }
    } else if (mode == "MIN") {
        int val = 0;
        if (!toInt(arg, val) || val < 0) {
            ok = false;
            return rows;
        }
        for (int i = 0; i < (int)ids.size(); i++) {
            Task *task = store.find(ids[i]);
            if (task != nullptr && matchMinDur(*task, val)) {
                rows.push_back(*task);
            }
        }
    } else if (mode == "NAME") {
        if (!validName(arg)) {
            ok = false;
            return rows;
        }
        for (int i = 0; i < (int)ids.size(); i++) {
            Task *task = store.find(ids[i]);
            if (task != nullptr && matchName(*task, arg)) {
                rows.push_back(*task);
            }
        }
    } else {
        ok = false;
        return rows;
    }
    return rows;
}

std::vector<std::string> formatRows(const std::vector<Task> &rows) {
    std::vector<std::string> lines;
    lines.push_back("Q " + std::to_string((int)rows.size()));
    for (int i = 0; i < (int)rows.size(); i++) {
        const Task &task = rows[i];
        std::string line = "T " + std::to_string(task.tid) + " " + task.name + " ";
        line += std::to_string(task.dur) + " " + std::to_string(task.prio) + " ";
        line += std::to_string(task.fixed);
        lines.push_back(line);
    }
    return lines;
}

std::vector<std::string> runQuery(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 2) {
        lines.push_back("ERR E_ARG");
        return lines;
    }
    std::string mode = toUpper(args[0]);
    bool ok = false;
    std::vector<Task> rows = collect(store, mode, args[1], ok);
    if (!ok) {
        lines.push_back("ERR E_ARG");
        return lines;
    }
    return formatRows(rows);
}
