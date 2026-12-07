#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool comes_before(const Task &left, const Task &right, const string &sort_key, bool descending) {
    int comparison = 0;
    if (sort_key == "title") {
        comparison = left.title < right.title ? -1 : (left.title > right.title ? 1 : 0);
    } else if (sort_key == "priority") {
        comparison = left.priority < right.priority ? -1 : (left.priority > right.priority ? 1 : 0);
    } else if (sort_key == "duration") {
        comparison = left.duration < right.duration ? -1 : (left.duration > right.duration ? 1 : 0);
    } else if (sort_key == "start") {
        comparison = left.start < right.start ? -1 : (left.start > right.start ? 1 : 0);
    } else {
        comparison = left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
    }
    if (descending) {
        comparison = -comparison;
    }
    if (comparison != 0) {
        return comparison < 0;
    }
    return left.id < right.id;
}

bool selected_task(const Task &task, const FilterSpec &spec) {
    if (spec.has_status && task.status != spec.status) {
        return false;
    }
    if (task.priority < spec.pmin || task.priority > spec.pmax) {
        return false;
    }
    if (spec.scheduled_mode == 1 && !dom_scheduled(task)) {
        return false;
    }
    if (spec.scheduled_mode == 0 && dom_scheduled(task)) {
        return false;
    }
    return true;
}

}  // namespace

vector<string> engine::srch_filter(const vector<Task> &tasks, const FilterSpec &spec) {
    vector<Task> selected;
    for (const Task &task : tasks) {
        if (selected_task(task, spec)) {
            selected.push_back(task);
        }
    }
    sort(selected.begin(), selected.end(), [&spec](const Task &left, const Task &right) {
        return comes_before(left, right, spec.sort_key, spec.descending);
    });
    if (selected.size() > static_cast<size_t>(spec.limit)) {
        selected.resize(static_cast<size_t>(spec.limit));
    }
    vector<string> lines;
    for (const Task &task : selected) {
        lines.push_back(dom_render(task));
    }
    return lines;
}

vector<string> engine::srch_leaderboard(const vector<Task> &tasks, i64 count) {
    vector<Task> ordered = tasks;
    sort(ordered.begin(), ordered.end(), [](const Task &left, const Task &right) {
        if (left.priority != right.priority) {
            return left.priority > right.priority;
        }
        if (left.duration != right.duration) {
            return left.duration < right.duration;
        }
        return left.id < right.id;
    });
    vector<string> lines;
    const size_t amount = min(static_cast<size_t>(count), ordered.size());
    for (size_t index = 0; index < amount; ++index) {
        const Task &task = ordered[index];
        lines.push_back("rank=" + to_string(index + 1) + " id=" + task.id +
                        " priority=" + to_string(task.priority) +
                        " duration=" + to_string(task.duration));
    }
    return lines;
}
