#include "common.hpp"

using namespace std;
using namespace engine;

static bool domain_alnum(char value) {
    return (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z') ||
           (value >= '0' && value <= '9');
}

bool engine::identifier_ok(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < text.size(); ++index) {
        char value = text[index];
        if (!domain_alnum(value) && value != '_' && value != '-') {
            return false;
        }
    }
    return true;
}

bool engine::name_ok(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (size_t index = 0; index < text.size(); ++index) {
        char value = text[index];
        if (!domain_alnum(value) && value != '_' && value != '-' && value != '.' &&
            value != ':' && value != '+') {
            return false;
        }
    }
    return true;
}

bool engine::make_task(const string &id, const string &name, i64 duration,
                       i64 priority, i64 deadline, Task &out) {
    if (!identifier_ok(id) || !name_ok(name)) {
        return false;
    }
    if (duration < 1 || duration > 100000 || priority < 0 || priority > 100) {
        return false;
    }
    if (deadline < 0 || deadline > 1000000) {
        return false;
    }
    out.id = id;
    out.name = name;
    out.duration = duration;
    out.priority = priority;
    out.deadline = deadline;
    return true;
}

string engine::render_task(const Task &task) {
    ostringstream output;
    output << "id=" << task.id << " name=" << task.name
           << " duration=" << task.duration << " priority=" << task.priority
           << " deadline=" << task.deadline;
    return output.str();
}

vector<Task> engine::clone_tasks(const vector<Task> &tasks) {
    vector<Task> copy;
    copy.reserve(tasks.size());
    for (const Task &task : tasks) {
        copy.push_back(task);
    }
    return copy;
}
