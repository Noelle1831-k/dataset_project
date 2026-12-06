#include "app.hpp"

static std::vector<std::string> reportEmps(Store &st) {
    std::vector<std::string> lines;
    std::vector<Employee *> rows = sortedEmps(st);
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        Employee *emp = rows[i];
        int load = empLoad(st, emp->id);
        int active = empActiveCount(st, emp->id);
        int free = emp->cap - load;
        lines.push_back("EMP " + std::to_string(emp->id) + " " + emp->name +
            " cap=" + std::to_string(emp->cap) + " load=" + std::to_string(load) +
            " free=" + std::to_string(free) + " tasks=" + std::to_string(active) +
            " util=" + std::to_string(utilBp(load, emp->cap)));
    }
    return lines;
}

static std::vector<std::string> reportTasks(Store &st) {
    std::vector<std::string> lines;
    std::vector<Task *> rows = sortedTasks(st);
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(formatTask(*rows[i]));
    }
    return lines;
}

static std::vector<std::string> reportOneEmp(Store &st, const std::string &tok) {
    long long value = 0;
    if (!parseInteger(tok, value)) {
        return {"ERR PARSE"};
    }
    int eid = (int)value;
    Employee *emp = findEmp(st, eid);
    if (emp == NULL) {
        return {"ERR NO_EMP"};
    }
    int load = empLoad(st, eid);
    std::vector<std::string> lines;
    lines.push_back("EMP " + std::to_string(eid) + " " + emp->name + " load=" +
        std::to_string(load) + "/" + std::to_string(emp->cap) + " tasks=" +
        std::to_string(empActiveCount(st, eid)));
    std::vector<Task *> picked = empTasks(st, eid);
    std::sort(picked.begin(), picked.end(), [](Task *left, Task *right) {
        if (left->deadline != right->deadline) {
            return left->deadline < right->deadline;
        }
        if (left->priority != right->priority) {
            return left->priority > right->priority;
        }
        return left->id < right->id;
    });
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        lines.push_back(formatTask(*picked[i]));
    }
    return lines;
}

static std::vector<std::string> reportOverdue(Store &st, const std::string &tok) {
    long long value = 0;
    if (!parseInteger(tok, value)) {
        return {"ERR PARSE"};
    }
    if (!inRange(value, 0, 100000)) {
        return {"ERR RANGE"};
    }
    int day = (int)value;
    std::vector<Task *> picked;
    std::vector<Task *> rows = sortedTasks(st);
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i]->pct < 100 && rows[i]->deadline < day) {
            picked.push_back(rows[i]);
        }
    }
    std::sort(picked.begin(), picked.end(), [](Task *left, Task *right) {
        if (left->deadline != right->deadline) {
            return left->deadline < right->deadline;
        }
        return left->id < right->id;
    });
    std::vector<std::string> lines;
    lines.push_back("OVERDUE " + std::to_string(day) + " count=" + std::to_string((int)picked.size()));
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        lines.push_back(formatTask(*picked[i]));
    }
    return lines;
}

static std::vector<std::string> reportSearch(Store &st, const std::string &tok) {
    if (!isWord(tok, 16)) {
        return {"ERR PARSE"};
    }
    std::vector<Task *> picked;
    std::vector<Task *> rows = sortedTasks(st);
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i]->skill == tok) {
            picked.push_back(rows[i]);
        }
    }
    std::sort(picked.begin(), picked.end(), [](Task *left, Task *right) {
        if (left->priority != right->priority) {
            return left->priority > right->priority;
        }
        if (left->deadline != right->deadline) {
            return left->deadline < right->deadline;
        }
        return left->id < right->id;
    });
    std::vector<std::string> lines;
    lines.push_back("SEARCH " + tok + " count=" + std::to_string((int)picked.size()));
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        lines.push_back(formatTask(*picked[i]));
    }
    return lines;
}

std::vector<std::string> report(Store &st, const std::vector<std::string> &toks) {
    if (toks.size() < 1) {
        return {"ERR PARSE"};
    }
    std::string mode = toks[0];
    if (mode == "EMP") {
        if (toks.size() == 1) {
            return reportEmps(st);
        }
        if (toks.size() == 2) {
            return reportOneEmp(st, toks[1]);
        }
        return {"ERR PARSE"};
    }
    if (mode == "TASKS" && toks.size() == 1) {
        return reportTasks(st);
    }
    if (mode == "OVERDUE" && toks.size() == 2) {
        return reportOverdue(st, toks[1]);
    }
    if (mode == "RANK" && toks.size() == 2) {
        long long value = 0;
        if (!parseInteger(toks[1], value)) {
            return {"ERR PARSE"};
        }
        if (!inRange(value, 1, 1000)) {
            return {"ERR RANGE"};
        }
        return rankEmps(st, (int)value);
    }
    if (mode == "STATS" && toks.size() == 2) {
        long long value = 0;
        if (!parseInteger(toks[1], value)) {
            return {"ERR PARSE"};
        }
        if (!inRange(value, 0, 100000)) {
            return {"ERR RANGE"};
        }
        return statsLines(st, (int)value);
    }
    if (mode == "SEARCH" && toks.size() == 2) {
        return reportSearch(st, toks[1]);
    }
    return {"ERR UNKNOWN"};
}
