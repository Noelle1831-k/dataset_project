#include "app.hpp"

using namespace std;

int score_of(const Task &task) {
    return task.priority * 10000 - task.deadline;
}

static bool rank_less(const Task &left, const Task &right) {
    int left_score = score_of(left);
    int right_score = score_of(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return left.id < right.id;
}

static bool plan_less(const Task &left, const Task &right) {
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    if (left.deadline != right.deadline) {
        return left.deadline < right.deadline;
    }
    return left.id < right.id;
}

vector<Task> ranked_tasks(Store &db, int limit) {
    vector<Task> tasks;
    vector<int> ids = sort_ids(db);
    for (size_t index = 0; index < ids.size(); index += 1) {
        Task *task = find_task(db, ids[index]);
        if (task != NULL) {
            tasks.push_back(*task);
        }
    }
    std::sort(tasks.begin(), tasks.end(), rank_less);
    if (limit < static_cast<int>(tasks.size())) {
        tasks.resize(static_cast<size_t>(limit));
    }
    return tasks;
}

vector<Task> candidate_tasks(Store &db) {
    vector<Task> candidates;
    vector<int> ids = sort_ids(db);
    for (size_t index = 0; index < ids.size(); index += 1) {
        Task *task = find_task(db, ids[index]);
        if (task == NULL) {
            continue;
        }
        if (!task->done) {
            candidates.push_back(*task);
        }
    }
    std::sort(candidates.begin(), candidates.end(), plan_less);
    return candidates;
}

vector<string> handle_rank(Store &db, const vector<string> &args) {
    if (args.size() != 1) {
        return vector<string>(1, "ERR ARG");
    }
    int limit = 0;
    if (!parse_int(args[0], limit) || !in_range(limit, 1, 1000000)) {
        return vector<string>(1, "ERR ARG");
    }
    vector<Task> tasks = ranked_tasks(db, limit);
    vector<string> lines;
    lines.push_back("RANK " + to_string(tasks.size()));
    for (size_t index = 0; index < tasks.size(); index += 1) {
        Task &task = tasks[index];
        string row = "ITEM " + to_string(index + 1) + " " + to_string(task.id);
        row += " " + to_string(task.priority) + " " + to_string(task.duration);
        row += " " + to_string(task.deadline) + " " + to_string(score_of(task));
        row += " " + task.title;
        lines.push_back(row);
    }
    return lines;
}

vector<string> handle_plan(Store &db, const vector<string> &args) {
    if (args.size() != 1) {
        return vector<string>(1, "ERR ARG");
    }
    int capacity = 0;
    if (!parse_int(args[0], capacity) || !in_range(capacity, 0, 100000)) {
        return vector<string>(1, "ERR ARG");
    }
    vector<Task> candidates = candidate_tasks(db);
    vector<Task> scheduled;
    int used = 0;
    int skipped = 0;
    for (size_t index = 0; index < candidates.size(); index += 1) {
        Task &task = candidates[index];
        if (used + task.duration <= capacity) {
            used += task.duration;
            scheduled.push_back(task);
        } else {
            skipped += 1;
        }
    }
    vector<string> lines;
    lines.push_back("PLAN " + to_string(scheduled.size()) + " " + to_string(used) + " " + to_string(skipped));
    for (size_t index = 0; index < scheduled.size(); index += 1) {
        Task &task = scheduled[index];
        string row = "ITEM " + to_string(task.id) + " " + to_string(task.priority);
        row += " " + to_string(task.duration) + " " + to_string(task.deadline);
        row += " " + task.title;
        lines.push_back(row);
    }
    return lines;
}
