#include "app.hpp"

using namespace std;

static bool rank_less(const Task &a, const Task &b) {
    if (a.priority != b.priority) {
        return a.priority > b.priority;
    }
    if (a.deadline != b.deadline) {
        return a.deadline < b.deadline;
    }
    return a.tid < b.tid;
}

static vector<Task> ranked_tasks(Store &store, int limit) {
    vector<Task> pending;
    for (map<int, Task>::iterator it = store.tasks.begin(); it != store.tasks.end(); ++it) {
        if (it->second.status(store.today) != "DONE") {
            pending.push_back(it->second);
        }
    }
    sort(pending.begin(), pending.end(), rank_less);
    vector<Task> chosen;
    int take = limit < (int)pending.size() ? limit : (int)pending.size();
    for (int i = 0; i < take; i += 1) {
        chosen.push_back(pending[i]);
    }
    return chosen;
}

vector<string> report_top(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return {"ERR SYNTAX"};
    }
    long long limit = 0;
    if (!parse_bounded(tokens[0], 0, 1000, limit)) {
        return {"ERR RANGE"};
    }
    vector<Task> chosen = ranked_tasks(store, (int)limit);
    vector<string> lines;
    lines.push_back("TOP " + to_string(chosen.size()));
    for (size_t i = 0; i < chosen.size(); i += 1) {
        Task &task = chosen[i];
        lines.push_back("RANK " + to_string(i + 1) + " " + to_string(task.tid) + " " +
            to_string(task.priority) + " " + to_string(task.deadline) + " " +
            to_string(task.effort) + " " + to_string(task.progress) + " " +
            task.status(store.today));
    }
    return lines;
}
