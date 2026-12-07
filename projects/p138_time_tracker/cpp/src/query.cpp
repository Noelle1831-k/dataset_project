#include "app.hpp"

using namespace std;

static string rowText(const Task &task) {
    const char *state = task.since >= 0 ? "R" : "S";
    return "T " + to_string(task.tid) + " " + task.name + " " +
           to_string(task.elapsed) + " " + to_string(usageBps(task)) + " " + state;
}

Result runQuery(Store &store, const vector<string> &args) {
    if (args.empty()) {
        return errResult("ERR ARGS");
    }
    const string &mode = args[0];
    vector<Task *> picked;
    bool matched = true;
    if (mode == "ALL" && args.size() == 1) {
        picked = storeOrdered(store);
    } else if (mode == "RUNNING" && args.size() == 1) {
        vector<Task *> all = storeOrdered(store);
        for (size_t index = 0; index < all.size(); index += 1) {
            if (all[index]->since >= 0) {
                picked.push_back(all[index]);
            }
        }
    } else if (mode == "NAME" && args.size() == 2) {
        vector<Task *> all = storeOrdered(store);
        for (size_t index = 0; index < all.size(); index += 1) {
            if (all[index]->name.find(args[1]) != string::npos) {
                picked.push_back(all[index]);
            }
        }
    } else if (mode == "OVER" && args.size() == 2) {
        long long limit = 0;
        string err;
        if (!parseRange(args[1], 0, 10000, limit, err)) {
            return errResult(err);
        }
        vector<Task *> all = storeOrdered(store);
        for (size_t index = 0; index < all.size(); index += 1) {
            Task *task = all[index];
            if (task->budget > 0 && usageBps(*task) >= limit) {
                picked.push_back(task);
            }
        }
    } else {
        matched = false;
    }
    if (!matched) {
        return errResult("ERR ARGS");
    }
    string out;
    for (size_t index = 0; index < picked.size(); index += 1) {
        out += rowText(*picked[index]);
        out += "\n";
    }
    out += "END " + to_string(picked.size());
    return okResult(out);
}
