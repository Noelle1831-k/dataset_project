#include "app.hpp"

static bool matches(const Task &task, const string &status_filter, const string &member_filter) {
    if (status_filter != "ALL" && status_of(task) != status_filter) {
        return false;
    }
    if (member_filter != "ALL" && task.assignee != member_filter) {
        return false;
    }
    return true;
}

static string format_row(const Task &task) {
    string row = "T " + to_string(task.id) + " " + task.title + " " + task.assignee;
    row += " " + to_string(task.priority) + " " + to_string(task.deadline);
    row += " " + to_string(task.effort) + " " + to_string(task.progress);
    row += " " + status_of(task);
    return row;
}

vector<string> list_tasks(Store &state, const vector<string> &tokens) {
    string status_filter = "ALL";
    string member_filter = "ALL";
    if ((int)tokens.size() == 3) {
        status_filter = parse_status(tokens[1]);
        if (status_filter.empty()) {
            return vector<string>(1, "ERR ARG");
        }
        if (upper_word(tokens[2]) == "ALL") {
            member_filter = "ALL";
        } else if (!is_word(tokens[2])) {
            return vector<string>(1, "ERR ARG");
        } else {
            member_filter = tokens[2];
        }
    } else if ((int)tokens.size() != 1) {
        return vector<string>(1, "ERR SYNTAX");
    }
    vector<string> rows;
    for (size_t index = 0; index < state.tasks.size(); index++) {
        const Task &task = state.tasks[index];
        if (matches(task, status_filter, member_filter)) {
            rows.push_back(format_row(task));
        }
    }
    vector<string> lines;
    lines.push_back("LIST " + to_string(rows.size()));
    lines.insert(lines.end(), rows.begin(), rows.end());
    return lines;
}
