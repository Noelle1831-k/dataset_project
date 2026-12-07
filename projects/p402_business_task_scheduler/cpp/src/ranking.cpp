#include "app.hpp"

bool compare_tasks(const Task &left, const Task &right) {
    if (left.priority != right.priority) {
        return left.priority < right.priority;
    }
    if (left.deadline != right.deadline) {
        return left.deadline < right.deadline;
    }
    return left.id < right.id;
}

vector<Task> candidates(Store &state, const string &member_filter) {
    vector<Task> result;
    for (size_t index = 0; index < state.tasks.size(); index++) {
        const Task &task = state.tasks[index];
        if (status_of(task) == "DONE") {
            continue;
        }
        if (member_filter != "ALL" && task.assignee != member_filter) {
            continue;
        }
        result.push_back(task);
    }
    return result;
}

int score_of(const Task &task) {
    return (6 - task.priority) * 1000 - task.deadline;
}

vector<string> rank_tasks(Store &state, const vector<string> &tokens) {
    if ((int)tokens.size() != 3) {
        return vector<string>(1, "ERR SYNTAX");
    }
    int limit = 0;
    string error;
    if (!parse_domain(tokens[1], 1, 1000, limit, error)) {
        return vector<string>(1, error);
    }
    bool is_all = upper_word(tokens[2]) == "ALL";
    if (!is_all && !is_word(tokens[2])) {
        return vector<string>(1, "ERR ARG");
    }
    vector<Task> items = candidates(state, is_all ? string("ALL") : tokens[2]);
    sort(items.begin(), items.end(), compare_tasks);
    size_t take = items.size();
    if ((int)take > limit) {
        take = (size_t)limit;
    }
    vector<string> rows;
    for (size_t position = 0; position < take; position++) {
        const Task &task = items[position];
        string row = "R " + to_string((int)position + 1) + " " + to_string(task.id);
        row += " " + to_string(score_of(task));
        rows.push_back(row);
    }
    vector<string> lines;
    lines.push_back("RANK " + to_string(rows.size()));
    lines.insert(lines.end(), rows.begin(), rows.end());
    return lines;
}
