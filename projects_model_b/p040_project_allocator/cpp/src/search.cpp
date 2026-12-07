#include "common.hpp"

using namespace std;

namespace engine {

bool srch_matches(const State &state, const Task &task, const string &status,
                  const string &role, const string &tid, i64 min_priority,
                  i64 effort_min, i64 effort_max) {
    if (status != "all") {
        string current = dom_task_status(task, state.tasks,
                                         state.project.elapsed,
                                         state.project.deadline);
        if (current != status) {
            return false;
        }
    }
    if (!role.empty() && task.role != role) {
        return false;
    }
    if (!tid.empty() && task.tid != tid) {
        return false;
    }
    if (task.priority < min_priority) {
        return false;
    }
    return effort_min <= task.effort && task.effort <= effort_max;
}

vector<Task> srch_filter(const State &state, const string &status,
                         const string &role, const string &tid,
                         i64 min_priority, i64 effort_min, i64 effort_max,
                         const string &sort_key) {
    vector<Task> matches;
    for (const auto &entry : state.tasks) {
        if (srch_matches(state, entry.second, status, role, tid, min_priority,
                         effort_min, effort_max)) {
            matches.push_back(entry.second);
        }
    }
    if (sort_key == "id") {
        sort(matches.begin(), matches.end(), [](const Task &left, const Task &right) {
            return left.tid < right.tid;
        });
    } else if (sort_key == "remaining") {
        sort(matches.begin(), matches.end(), [](const Task &left, const Task &right) {
            if (left.remaining != right.remaining) {
                return left.remaining > right.remaining;
            }
            return left.tid < right.tid;
        });
    } else if (sort_key == "status") {
        sort(matches.begin(), matches.end(), [&state](const Task &left, const Task &right) {
            string a = dom_task_status(left, state.tasks, state.project.elapsed,
                                        state.project.deadline);
            string b = dom_task_status(right, state.tasks, state.project.elapsed,
                                        state.project.deadline);
            if (a != b) {
                return a < b;
            }
            if (left.priority != right.priority) {
                return left.priority > right.priority;
            }
            return left.tid < right.tid;
        });
    } else {
        sort(matches.begin(), matches.end(), [](const Task &left, const Task &right) {
            if (left.priority != right.priority) {
                return left.priority > right.priority;
            }
            return left.tid < right.tid;
        });
    }
    return matches;
}

string srch_render(const State &state, const Task &task) {
    string dep = task.dep.empty() ? "-" : task.dep;
    string done_at = task.done_at >= 0 ? to_string(task.done_at) : "-";
    string status = dom_task_status(task, state.tasks, state.project.elapsed,
                                    state.project.deadline);
    ostringstream out;
    out << "TASK id=" << task.tid << " role=" << task.role
        << " status=" << status << " rem=" << task.remaining
        << " effort=" << task.effort << " priority=" << task.priority
        << " dep=" << dep << " done_at=" << done_at;
    return out.str();
}

} // namespace engine
