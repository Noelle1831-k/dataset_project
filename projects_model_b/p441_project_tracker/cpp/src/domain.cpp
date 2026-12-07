#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::risk_of(const Project &project) {
    i64 remaining = MAX_PROGRESS - project.progress;
    return (remaining * project.budget) / 1000;
}

string engine::render_project(const Project &project) {
    string line = "PROJECT id=" + project.pid;
    line += " owner=" + project.owner;
    line += " status=" + project.status;
    line += " progress=" + to_string(project.progress);
    line += " budget=" + to_string(project.budget);
    line += " due=" + to_string(project.due);
    line += " tasks=" + to_string(project.tasks);
    line += " risk=" + to_string(risk_of(project));
    return line;
}

bool engine::status_valid(const string &value) {
    return value == STATUS_OPEN || value == STATUS_HOLD || value == STATUS_DONE;
}

bool engine::is_stalled(const Project &project) {
    return project.status == STATUS_OPEN && project.progress < STALL_LIMIT;
}

Project engine::build_project(const string &pid, const string &title,
                              const string &owner, i64 budget, i64 due) {
    Project project;
    project.pid = pid;
    project.title = title;
    project.owner = owner;
    project.status = STATUS_OPEN;
    project.progress = 0;
    project.budget = budget;
    project.due = due;
    project.tasks = 0;
    return project;
}
