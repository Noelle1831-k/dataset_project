#include "app.hpp"

std::vector<std::string> addTask(State &state,
                                 const std::vector<std::string> &tokens) {
    if (!validAddArgs(tokens)) {
        return {"ERR ARG"};
    }
    const std::string &id = tokens[1];
    if (findTask(state, id) != nullptr) {
        return {"ERR DUP_ID"};
    }
    if (state.tasks.size() >= static_cast<size_t>(CAPACITY)) {
        return {"ERR CAPACITY"};
    }
    long long priority = 0;
    long long duration = 0;
    long long deadline = 0;
    parseUint(tokens[3], 1, 5, priority);
    parseUint(tokens[4], 1, 1440, duration);
    parseUint(tokens[5], 0, 100000, deadline);
    Task task = makeTask(id, tokens[2], static_cast<int>(priority),
                         static_cast<int>(duration),
                         static_cast<int>(deadline));
    recordHistory(state, "ADD");
    state.tasks.push_back(task);
    return {"OK ADD " + id};
}

std::vector<std::string> updateTask(State &state,
                                    const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return {"ERR ARG"};
    }
    long long priority = 0;
    long long duration = 0;
    long long deadline = 0;
    if (!validId(tokens[1]) ||
        !parseUint(tokens[2], 1, 5, priority) ||
        !parseUint(tokens[3], 1, 1440, duration) ||
        !parseUint(tokens[4], 0, 100000, deadline)) {
        return {"ERR ARG"};
    }
    Task *task = findTask(state, tokens[1]);
    if (task == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (task->status != 0) {
        return {"ERR STATE"};
    }
    recordHistory(state, "UPDATE");
    task->priority = static_cast<int>(priority);
    task->duration = static_cast<int>(duration);
    task->deadline = static_cast<int>(deadline);
    task->start = -1;
    task->end = -1;
    return {"OK UPDATE " + tokens[1]};
}

std::vector<std::string> deleteTask(State &state,
                                    const std::vector<std::string> &tokens) {
    if (tokens.size() != 2 || !validId(tokens[1])) {
        return {"ERR ARG"};
    }
    if (findTask(state, tokens[1]) == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    recordHistory(state, "DELETE");
    removeTask(state, tokens[1]);
    return {"OK DELETE " + tokens[1]};
}

std::vector<std::string> completeTask(State &state,
                                      const std::vector<std::string> &tokens) {
    if (tokens.size() != 2 || !validId(tokens[1])) {
        return {"ERR ARG"};
    }
    Task *task = findTask(state, tokens[1]);
    if (task == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (task->status != 0) {
        return {"ERR STATE"};
    }
    recordHistory(state, "COMPLETE");
    task->status = 1;
    task->start = -1;
    task->end = -1;
    return {"OK COMPLETE " + tokens[1]};
}

std::vector<std::string> planDay(State &state,
                                 const std::vector<std::string> &tokens) {
    int start = 0;
    int end = 0;
    if (!parseWindow(tokens, start, end)) {
        return {"ERR ARG"};
    }
    recordHistory(state, "PLAN");
    clearSchedule(state);
    int cursor = start;
    int placed = 0;
    int used = 0;
    std::vector<std::string> lines;
    std::vector<Task *> ordered = scheduleOrder(state);
    for (size_t index = 0; index < ordered.size(); index += 1) {
        Task *task = ordered[index];
        int blockEnd = cursor + task->duration;
        if (blockEnd > end) {
            continue;
        }
        task->start = cursor;
        task->end = blockEnd;
        lines.push_back("SLOT " + task->id + " " + std::to_string(cursor) +
                        " " + std::to_string(blockEnd));
        cursor = blockEnd;
        placed += 1;
        used += task->duration;
    }
    state.lastStart = start;
    state.lastEnd = end;
    state.lastUsed = used;
    state.hasPlan = true;
    std::vector<std::string> output;
    output.push_back("PLAN " + std::to_string(placed) + " " +
                     std::to_string(used));
    for (size_t index = 0; index < lines.size(); index += 1) {
        output.push_back(lines[index]);
    }
    return output;
}
