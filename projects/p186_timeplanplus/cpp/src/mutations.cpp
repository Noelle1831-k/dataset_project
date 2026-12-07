#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

static const char *FIELD_NAMES[5] = {"prio", "deadline", "start", "dur", "done"};
static const int FIELD_LOWS[5] = {1, 0, 0, 1, 0};
static const int FIELD_HIGHS[5] = {5, 100000, 100000, 100000, 100000};

std::string doAdd(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR BAD_ARGS";
    }
    std::string id;
    std::string code = parseId(args[0], id);
    if (!code.empty()) {
        return "ERR " + code;
    }
    int values[4] = {0, 0, 0, 0};
    for (int index = 0; index < 4; ++index) {
        code = parseBounded(args[index + 1], FIELD_LOWS[index], FIELD_HIGHS[index],
                            values[index]);
        if (!code.empty()) {
            return "ERR " + code;
        }
    }
    if (findTask(state, id) != nullptr) {
        return "ERR DUP_ID";
    }
    Task task;
    task.id = id;
    task.prio = values[0];
    task.deadline = values[1];
    task.start = values[2];
    task.dur = values[3];
    task.done = 0;
    state.tasks.push_back(task);
    return "OK ADD " + id + " " + std::to_string(values[0]) + " "
        + std::to_string(values[1]) + " " + std::to_string(values[2]) + " "
        + std::to_string(values[3]);
}

std::string doUpd(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    std::string id;
    std::string code = parseId(args[0], id);
    if (!code.empty()) {
        return "ERR " + code;
    }
    Task *task = findTask(state, id);
    if (task == nullptr) {
        return "ERR NO_ID";
    }
    int field = -1;
    for (int index = 0; index < 5; ++index) {
        if (args[1] == FIELD_NAMES[index]) {
            field = index;
        }
    }
    if (field < 0) {
        return "ERR BAD_FIELD";
    }
    int high = FIELD_HIGHS[field];
    if (field == 4) {
        high = task->dur;
    }
    int value = 0;
    code = parseBounded(args[2], FIELD_LOWS[field], high, value);
    if (!code.empty()) {
        return "ERR " + code;
    }
    if (field == 3 && value < task->done) {
        return "ERR BAD_RANGE";
    }
    if (field == 0) {
        task->prio = value;
    } else if (field == 1) {
        task->deadline = value;
    } else if (field == 2) {
        task->start = value;
    } else if (field == 3) {
        task->dur = value;
    } else {
        task->done = value;
    }
    return "OK UPD " + id + " " + FIELD_NAMES[field] + " " + std::to_string(value);
}

std::string doDel(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    std::string id;
    std::string code = parseId(args[0], id);
    if (!code.empty()) {
        return "ERR " + code;
    }
    for (std::size_t index = 0; index < state.tasks.size(); ++index) {
        if (state.tasks[index].id == id) {
            state.tasks.erase(state.tasks.begin() + static_cast<long>(index));
            return "OK DEL " + id;
        }
    }
    return "ERR NO_ID";
}

std::string doLog(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR BAD_ARGS";
    }
    std::string id;
    std::string code = parseId(args[0], id);
    if (!code.empty()) {
        return "ERR " + code;
    }
    int minutes = 0;
    code = parseBounded(args[1], 1, 100000, minutes);
    if (!code.empty()) {
        return "ERR " + code;
    }
    Task *task = findTask(state, id);
    if (task == nullptr) {
        return "ERR NO_ID";
    }
    if (task->done >= task->dur) {
        return "ERR ALREADY_DONE";
    }
    task->done += minutes;
    if (task->done > task->dur) {
        task->done = task->dur;
    }
    return "OK LOG " + id + " " + std::to_string(task->done) + " "
        + std::to_string(task->dur) + " " + taskStatus(*task);
}

std::string doHabit(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR BAD_ARGS";
    }
    std::string name;
    std::string code = parseId(args[0], name);
    if (!code.empty()) {
        return "ERR " + code;
    }
    int delta = 0;
    code = parseBounded(args[1], -1000, 1000, delta);
    if (!code.empty()) {
        return "ERR " + code;
    }
    if (delta == 0) {
        return "ERR BAD_RANGE";
    }
    Habit &entry = habitEntry(state, name);
    entry.count += delta;
    if (entry.count < 0) {
        entry.count = 0;
    }
    if (delta > 0) {
        entry.streak += 1;
        if (entry.streak > entry.best) {
            entry.best = entry.streak;
        }
    } else {
        entry.streak = 0;
    }
    return "OK HABIT " + name + " " + std::to_string(entry.count) + " "
        + std::to_string(entry.streak) + " " + std::to_string(entry.best);
}
