#include "app.hpp"

using namespace std;

bool matches(const Task &task, const string &status, int low, int high) {
    if (status != "ALL" && !((task.done && status == "DONE") || (!task.done && status == "TODO"))) {
        return false;
    }
    if (task.priority < low || task.priority > high) {
        return false;
    }
    return true;
}

vector<Task> filter_tasks(Store &db, const string &status, int low, int high) {
    vector<Task> result;
    vector<int> ids = sort_ids(db);
    for (size_t index = 0; index < ids.size(); index += 1) {
        Task *task = find_task(db, ids[index]);
        if (task == NULL) {
            continue;
        }
        if (matches(*task, status, low, high)) {
            result.push_back(*task);
        }
    }
    return result;
}

vector<string> handle_query(Store &db, const vector<string> &args) {
    if (args.size() != 3) {
        return vector<string>(1, "ERR ARG");
    }
    string status = parse_status(args[0]);
    int low = 0;
    int high = 0;
    if (status.empty() || !parse_int(args[1], low) || !parse_int(args[2], high)) {
        return vector<string>(1, "ERR ARG");
    }
    if (!in_range(low, 1, 5) || !in_range(high, 1, 5) || low > high) {
        return vector<string>(1, "ERR ARG");
    }
    vector<Task> hits = filter_tasks(db, status, low, high);
    vector<string> lines;
    lines.push_back("QUERY " + to_string(hits.size()));
    for (size_t index = 0; index < hits.size(); index += 1) {
        Task &task = hits[index];
        string row = "ITEM " + to_string(task.id) + " " + to_string(task.priority);
        row += " " + to_string(task.duration) + " " + to_string(task.deadline);
        row += " " + string(task.done ? "DONE" : "TODO") + " " + task.title;
        lines.push_back(row);
    }
    return lines;
}
