#include "common.hpp"
using namespace std;
using namespace engine;

const char *engine::status_name(Status status) {
    if (status == Status::Done) {
        return "done";
    }
    if (status == Status::Planned) {
        return "planned";
    }
    return "open";
}

Status engine::task_status(const Task &task) {
    if (task.spent >= task.est) {
        return Status::Done;
    }
    if (task.length > 0) {
        return Status::Planned;
    }
    return Status::Open;
}

i64 engine::remaining(const Task &task) {
    return task.est - task.spent;
}

i64 engine::deadline_limit(const Task &task) {
    return (task.deadline + 1) * DAY_MINUTES;
}
