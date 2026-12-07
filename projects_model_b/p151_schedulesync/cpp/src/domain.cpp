#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const char *kRequired[] = {"id", "title", "priority", "start", "duration"};

bool allowedBuild(const string &key) {
    for (const char *name : kRequired) {
        if (key == name) {
            return true;
        }
    }
    return false;
}

bool allowedUpdate(const string &key) {
    return key == "title" || key == "priority" || key == "start" ||
           key == "duration" || key == "status";
}

bool transitionAllowed(TaskState from, TaskState to) {
    if (from == TaskState::Planned) {
        return true;
    }
    if (from == TaskState::Done) {
        return to == TaskState::Planned || to == TaskState::Done;
    }
    return to == TaskState::Planned || to == TaskState::Skipped;
}
}  // namespace

bool engine::stateFrom(const string &text, TaskState &state) {
    if (text == "PLANNED") {
        state = TaskState::Planned;
        return true;
    }
    if (text == "DONE") {
        state = TaskState::Done;
        return true;
    }
    if (text == "SKIPPED") {
        state = TaskState::Skipped;
        return true;
    }
    return false;
}

string engine::stateName(TaskState state) {
    if (state == TaskState::Done) {
        return "DONE";
    }
    if (state == TaskState::Skipped) {
        return "SKIPPED";
    }
    return "PLANNED";
}

TaskOutcome engine::buildTask(const Pairs &pairs) {
    for (const auto &item : pairs.items) {
        if (!allowedBuild(item.first)) {
            return {std::nullopt, "ARG"};
        }
    }
    for (const char *name : kRequired) {
        if (!pairs.has(name)) {
            return {std::nullopt, "ARG"};
        }
    }
    const string *id = pairs.find("id");
    const string *title = pairs.find("title");
    if (id == nullptr || title == nullptr ||
        !validToken(*id, 20) || !validToken(*title, 24)) {
        return {std::nullopt, "ARG"};
    }
    i64 priority = 0;
    i64 start = 0;
    i64 duration = 0;
    const char *numeric[] = {"priority", "start", "duration"};
    i64 *values[] = {&priority, &start, &duration};
    for (int index = 0; index < 3; ++index) {
        const string *text = pairs.find(numeric[index]);
        if (text == nullptr || !parseUint(*text, *values[index])) {
            return {std::nullopt, "FORMAT"};
        }
    }
    if (priority < MIN_PRIORITY || priority > MAX_PRIORITY ||
        start < MIN_START || start > MAX_START ||
        duration < MIN_DURATION || duration > MAX_DURATION) {
        return {std::nullopt, "RANGE"};
    }
    Task task{*id, *title, static_cast<int>(priority), static_cast<int>(start),
              static_cast<int>(duration), TaskState::Planned};
    return {task, ""};
}

TaskOutcome engine::updateTask(const Task &task, const Pairs &pairs) {
    for (const auto &item : pairs.items) {
        if (!allowedUpdate(item.first)) {
            return {std::nullopt, "ARG"};
        }
    }
    if (pairs.size() == 0) {
        return {std::nullopt, "ARG"};
    }
    Task result = task;
    const string *title = pairs.find("title");
    if (title != nullptr) {
        if (!validToken(*title, 24)) {
            return {std::nullopt, "ARG"};
        }
        result.title = *title;
    }
    const char *numeric[] = {"priority", "start", "duration"};
    for (const char *key : numeric) {
        const string *text = pairs.find(key);
        if (text == nullptr) {
            continue;
        }
        i64 value = 0;
        if (!parseUint(*text, value)) {
            return {std::nullopt, "FORMAT"};
        }
        if (key[0] == 'p') {
            result.priority = static_cast<int>(value);
        } else if (key[0] == 's') {
            result.start = static_cast<int>(value);
        } else {
            result.duration = static_cast<int>(value);
        }
    }
    if (result.priority < MIN_PRIORITY || result.priority > MAX_PRIORITY ||
        result.start < MIN_START || result.start > MAX_START ||
        result.duration < MIN_DURATION || result.duration > MAX_DURATION) {
        return {std::nullopt, "RANGE"};
    }
    TaskState finalState = result.status;
    const string *status = pairs.find("status");
    if (status != nullptr) {
        if (!stateFrom(*status, finalState)) {
            return {std::nullopt, "ARG"};
        }
        if (!transitionAllowed(task.status, finalState)) {
            return {std::nullopt, "STATE"};
        }
        result.status = finalState;
    }
    const bool moved = pairs.has("priority") || pairs.has("start") ||
                       pairs.has("duration");
    if (moved && finalState != TaskState::Planned) {
        return {std::nullopt, "STATE"};
    }
    return {result, ""};
}

bool engine::overlaps(const Task &first, const Task &second) {
    if (first.status != TaskState::Planned ||
        second.status != TaskState::Planned) {
        return false;
    }
    return first.start < second.start + second.duration &&
           second.start < first.start + first.duration;
}

string engine::formatTask(const Task &task) {
    return "TASK id=" + task.id + " title=" + task.title +
           " priority=" + to_string(task.priority) +
           " start=" + to_string(task.start) +
           " duration=" + to_string(task.duration) +
           " status=" + stateName(task.status);
}
