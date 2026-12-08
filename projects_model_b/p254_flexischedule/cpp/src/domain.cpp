#include "common.hpp"

using namespace std;
using namespace engine;

static const set<string> kCategories = {"WORK", "LEARN", "HEALTH", "PERSONAL"};
static const set<string> kStatuses = {"ACTIVE", "DONE"};

bool engine::is_category(const string &value) {
    return kCategories.count(value) != 0;
}

bool engine::is_status(const string &value) {
    return kStatuses.count(value) != 0;
}

int engine::slot_end(const Task &task) {
    return task.slot_start < 0 ? -1 : task.slot_start + task.duration;
}

int engine::task_slack(const Task &task) {
    return task.window_end - task.window_start - task.duration;
}

bool engine::occupies(const Task &task) {
    return task.status == "ACTIVE" && task.slot_start >= 0;
}

bool engine::overlaps(int start_a, int end_a, int start_b, int end_b) {
    return start_a < end_b && start_b < end_a;
}

void engine::validate_task(const Task &task) {
    if (!is_category(task.category) || !is_status(task.status) ||
        task.duration > task.window_end - task.window_start) {
        throw ParseError{"E_VALUE"};
    }
}

Reply engine::ok_reply(const string &line) {
    Reply reply;
    reply.ok = true;
    reply.lines = {line};
    return reply;
}

Reply engine::error_reply(const string &code) {
    Reply reply;
    reply.lines = {"ERR " + code};
    return reply;
}
