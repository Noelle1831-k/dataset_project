#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const char *kFilterKeys[] = {"status", "priority", "min_priority",
                             "max_priority", "from", "to", "sort", "limit"};

struct Bound {
    bool good = true;
    i64 value = 0;
    string error;
};

bool allowedFilter(const string &key) {
    for (const char *name : kFilterKeys) {
        if (key == name) {
            return true;
        }
    }
    return false;
}

Bound bounded(const Pairs &pairs, const string &key, i64 low, i64 high,
              i64 fallback) {
    const string *text = pairs.find(key);
    if (text == nullptr) {
        return {true, fallback, ""};
    }
    i64 value = 0;
    if (!parseUint(*text, value)) {
        return {false, 0, "FORMAT"};
    }
    if (value < low || value > high) {
        return {false, 0, "RANGE"};
    }
    return {true, value, ""};
}

bool byId(const Task &first, const Task &second) {
    return first.id < second.id;
}

bool byPriority(const Task &first, const Task &second) {
    if (first.priority != second.priority) {
        return first.priority > second.priority;
    }
    if (first.start != second.start) {
        return first.start < second.start;
    }
    return byId(first, second);
}

bool byStart(const Task &first, const Task &second) {
    if (first.start != second.start) {
        return first.start < second.start;
    }
    if (first.priority != second.priority) {
        return first.priority > second.priority;
    }
    return byId(first, second);
}
}  // namespace

vector<string> engine::runFilter(const vector<Task> &tasks,
                                 const Pairs &pairs) {
    for (const auto &item : pairs.items) {
        if (!allowedFilter(item.first)) {
            return {"ERR ARG"};
        }
    }
    const string *statusText = pairs.find("status");
    const string status = statusText == nullptr ? "ALL" : *statusText;
    if (status != "ALL" && status != "PLANNED" && status != "DONE" &&
        status != "SKIPPED") {
        return {"ERR ARG"};
    }
    const Bound priority = bounded(pairs, "priority", MIN_PRIORITY,
                                   MAX_PRIORITY, -1);
    if (!priority.good) {
        return {"ERR " + priority.error};
    }
    const Bound pmin = bounded(pairs, "min_priority", MIN_PRIORITY,
                               MAX_PRIORITY, MIN_PRIORITY);
    if (!pmin.good) {
        return {"ERR " + pmin.error};
    }
    const Bound pmax = bounded(pairs, "max_priority", MIN_PRIORITY,
                               MAX_PRIORITY, MAX_PRIORITY);
    if (!pmax.good) {
        return {"ERR " + pmax.error};
    }
    if (pmin.value > pmax.value) {
        return {"ERR RANGE"};
    }
    const Bound low = bounded(pairs, "from", 0, MAX_START, 0);
    if (!low.good) {
        return {"ERR " + low.error};
    }
    const Bound high = bounded(pairs, "to", 0, MAX_START, MAX_START);
    if (!high.good) {
        return {"ERR " + high.error};
    }
    if (low.value > high.value) {
        return {"ERR RANGE"};
    }
    const Bound limit = bounded(pairs, "limit", 1, 10000, 10000);
    if (!limit.good) {
        return {"ERR " + limit.error};
    }
    const string *sortText = pairs.find("sort");
    const string mode = sortText == nullptr ? "start" : *sortText;
    if (mode != "start" && mode != "priority" && mode != "id") {
        return {"ERR ARG"};
    }
    vector<Task> matched;
    for (const Task &task : tasks) {
        if (status != "ALL" && stateName(task.status) != status) {
            continue;
        }
        if (priority.value >= 0 && task.priority != priority.value) {
            continue;
        }
        if (task.priority < pmin.value || task.priority > pmax.value) {
            continue;
        }
        if (task.start < low.value || task.start > high.value) {
            continue;
        }
        matched.push_back(task);
    }
    if (mode == "priority") {
        sort(matched.begin(), matched.end(), byPriority);
    } else if (mode == "id") {
        sort(matched.begin(), matched.end(), byId);
    } else {
        sort(matched.begin(), matched.end(), byStart);
    }
    if (matched.size() > static_cast<size_t>(limit.value)) {
        matched.resize(static_cast<size_t>(limit.value));
    }
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(matched.size()));
    for (const Task &task : matched) {
        lines.push_back(formatTask(task));
    }
    lines.push_back("END count=" + to_string(matched.size()));
    return lines;
}
