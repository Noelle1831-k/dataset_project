#include "app.hpp"

vector<string> stats(Store &state, const vector<string> &tokens) {
    if ((int)tokens.size() != 2) {
        return vector<string>(1, "ERR SYNTAX");
    }
    int now = 0;
    string error;
    if (!parse_domain(tokens[1], 0, 1000000, now, error)) {
        return vector<string>(1, error);
    }
    int total = 0;
    int open_count = 0;
    int active_count = 0;
    int done_count = 0;
    int overdue = 0;
    int progress_sum = 0;
    vector<int> deadlines;
    for (size_t index = 0; index < state.tasks.size(); index++) {
        const Task &task = state.tasks[index];
        total++;
        progress_sum += task.progress;
        deadlines.push_back(task.deadline);
        string status = status_of(task);
        if (status == "OPEN") {
            open_count++;
        } else if (status == "ACTIVE") {
            active_count++;
        } else {
            done_count++;
        }
        if (status != "DONE" && task.deadline < now) {
            overdue++;
        }
    }
    int average = 0;
    int median = 0;
    if (total > 0) {
        average = progress_sum / total;
        sort(deadlines.begin(), deadlines.end());
        median = deadlines[(size_t)((total - 1) / 2)];
    }
    string report = "STATS tasks=" + to_string(total);
    report += " open=" + to_string(open_count);
    report += " active=" + to_string(active_count);
    report += " done=" + to_string(done_count);
    report += " overdue=" + to_string(overdue);
    report += " avg_progress=" + to_string(average);
    report += " median_deadline=" + to_string(median);
    return vector<string>(1, report);
}

vector<string> sched(Store &state, const vector<string> &tokens) {
    if ((int)tokens.size() != 3) {
        return vector<string>(1, "ERR SYNTAX");
    }
    if (!is_word(tokens[1])) {
        return vector<string>(1, "ERR ARG");
    }
    int capacity = 0;
    string error;
    if (!parse_domain(tokens[2], 1, 100000, capacity, error)) {
        return vector<string>(1, error);
    }
    vector<Task> items = candidates(state, tokens[1]);
    sort(items.begin(), items.end(), compare_tasks);
    int used = 0;
    vector<Task> picked;
    vector<Task> skipped;
    for (size_t index = 0; index < items.size(); index++) {
        const Task &task = items[index];
        if (used + task.effort <= capacity) {
            used += task.effort;
            picked.push_back(task);
        } else {
            skipped.push_back(task);
        }
    }
    vector<string> lines;
    lines.push_back("SCHED " + tokens[1] + " " + to_string(used) + " " + to_string(skipped.size()));
    for (size_t index = 0; index < picked.size(); index++) {
        lines.push_back("S " + to_string(picked[index].id) + " " + to_string(picked[index].effort));
    }
    for (size_t index = 0; index < skipped.size(); index++) {
        lines.push_back("X " + to_string(skipped[index].id));
    }
    return lines;
}
