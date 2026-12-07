#include "app.hpp"

#include <cstddef>
#include <iostream>

std::string upperCommand(const std::string &word) {
    std::string result;
    for (std::size_t index = 0; index < word.size(); index += 1) {
        char current = word[index];
        result.push_back(static_cast<char>(current >= 'a' && current <= 'z'
            ? current - 32 : current));
    }
    return result;
}

std::string lowerWord(const std::string &word) {
    std::string result;
    for (std::size_t index = 0; index < word.size(); index += 1) {
        char current = word[index];
        result.push_back(static_cast<char>(current >= 'A' && current <= 'Z'
            ? current + 32 : current));
    }
    return result;
}

bool taskArguments(const std::vector<std::string> &tokens, int &taskId,
                   int &deadline, int &duration, int &priority) {
    if (tokens.size() != 5) {
        return false;
    }
    if (!parseInteger(tokens[1], taskId) || !validId(taskId)) {
        return false;
    }
    if (!parseInteger(tokens[2], deadline) || deadline < 0) {
        return false;
    }
    if (!parseInteger(tokens[3], duration) || duration < 1 || duration > 1440) {
        return false;
    }
    if (!parseInteger(tokens[4], priority) || priority < 1 || priority > 10) {
        return false;
    }
    return true;
}

bool singleId(const std::vector<std::string> &tokens, int &taskId) {
    if (tokens.size() != 2) {
        return false;
    }
    return parseInteger(tokens[1], taskId) && validId(taskId);
}

std::vector<std::string> scheduleRows(const Store &store, int horizon) {
    std::vector<std::string> rows;
    std::vector<Task> ordered = scheduleOrder(store);
    int cursor = 0;
    int scheduled = 0;
    for (std::size_t index = 0; index < ordered.size(); index += 1) {
        const Task &task = ordered[index];
        int finish = cursor + task.duration;
        if (finish > horizon) {
            rows.push_back("SKIP " + std::to_string(task.id) + " WINDOW");
            continue;
        }
        if (finish > task.deadline) {
            rows.push_back("SKIP " + std::to_string(task.id) + " DEADLINE");
            continue;
        }
        rows.push_back("SCHED " + std::to_string(task.id) + " " +
            std::to_string(cursor) + " " + std::to_string(finish));
        cursor = finish;
        scheduled += 1;
    }
    rows.push_back("END " + std::to_string(scheduled));
    return rows;
}

std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens) {
    std::vector<std::string> rows;
    std::string command = upperCommand(tokens[0]);
    int taskId = 0;
    int deadline = 0;
    int duration = 0;
    int priority = 0;
    if (command == "ADD" || command == "UPDATE") {
        if (!taskArguments(tokens, taskId, deadline, duration, priority)) {
            rows.push_back("ERR ARG");
            return rows;
        }
        std::string error = command == "ADD"
            ? addTask(store, taskId, deadline, duration, priority)
            : updateTask(store, taskId, deadline, duration, priority);
        if (!error.empty()) {
            rows.push_back("ERR " + error);
            return rows;
        }
        rows.push_back("OK " + std::string(command == "ADD" ? "ADD " : "UPD ") +
            std::to_string(taskId));
        return rows;
    }
    if (command == "DELETE" || command == "COMPLETE") {
        if (!singleId(tokens, taskId)) {
            rows.push_back("ERR ARG");
            return rows;
        }
        std::string error = command == "DELETE"
            ? deleteTask(store, taskId) : completeTask(store, taskId);
        if (!error.empty()) {
            rows.push_back("ERR " + error);
            return rows;
        }
        rows.push_back("OK " + std::string(command == "DELETE" ? "DEL " : "COMP ") +
            std::to_string(taskId));
        return rows;
    }
    if (command == "UNDO") {
        if (tokens.size() > 2) {
            rows.push_back("ERR SYNTAX");
            return rows;
        }
        int count = 1;
        if (tokens.size() == 2) {
            if (!parseInteger(tokens[1], count) || count < 1 || count > 100) {
                rows.push_back("ERR ARG");
                return rows;
            }
        }
        if (!undoActions(store, count)) {
            rows.push_back("ERR NO_HISTORY");
            return rows;
        }
        rows.push_back("OK UNDO " + std::to_string(count));
        return rows;
    }
    if (command == "LIST") {
        int low = 0;
        int high = 0;
        if (tokens.size() < 2 || !validMode(tokens[1])) {
            rows.push_back("ERR ARG");
            return rows;
        }
        if (!parseRange(tokens, low, high)) {
            rows.push_back("ERR ARG");
            return rows;
        }
        return listRows(store, lowerWord(tokens[1]), low, high);
    }
    if (command == "SCHEDULE") {
        if (tokens.size() != 2) {
            rows.push_back("ERR SYNTAX");
            return rows;
        }
        int horizon = 0;
        if (!parseInteger(tokens[1], horizon) || horizon < 0) {
            rows.push_back("ERR ARG");
            return rows;
        }
        return scheduleRows(store, horizon);
    }
    if (command == "STATS") {
        if (tokens.size() > 2) {
            rows.push_back("ERR SYNTAX");
            return rows;
        }
        int now = 0;
        if (tokens.size() == 2) {
            if (!parseInteger(tokens[1], now) || now < 0) {
                rows.push_back("ERR ARG");
                return rows;
            }
        }
        return statsRows(store, now);
    }
    rows.push_back("ERR SYNTAX");
    return rows;
}

int main(void) {
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperCommand(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> rows = dispatch(store, tokens);
        for (std::size_t index = 0; index < rows.size(); index += 1) {
            std::cout << rows[index] << "\n";
        }
    }
    return 0;
}
