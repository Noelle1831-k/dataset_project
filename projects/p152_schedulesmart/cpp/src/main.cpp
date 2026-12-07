#include "app.hpp"

#include <iostream>

static std::vector<std::string> planLines(const std::vector<Task> &items) {
    PlanResult result = planSchedule(items, DAY_CAPACITY);
    std::vector<std::string> lines;
    lines.push_back("SCHED " + std::to_string(result.assignments.size()) + " " +
                    std::to_string(result.late.size()) + " " + std::to_string(result.usedDays));
    for (std::size_t i = 0; i < result.assignments.size(); i += 1) {
        const Slot &slot = result.assignments[i];
        lines.push_back("A " + slot.id + " " + std::to_string(slot.day) + " " +
                        std::to_string(slot.start) + " " + std::to_string(slot.end));
    }
    for (std::size_t i = 0; i < result.late.size(); i += 1) {
        const Task &task = result.late[i];
        lines.push_back("L " + task.id + " " + std::to_string(task.deadline));
    }
    return lines;
}

static std::vector<std::string> rankLines(const std::vector<Task> &items, int limit) {
    std::vector<Scored> pairs = ranked(items, limit);
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(pairs.size()));
    for (std::size_t i = 0; i < pairs.size(); i += 1) {
        lines.push_back(std::to_string(i + 1) + " " + pairs[i].id + " " + std::to_string(pairs[i].score));
    }
    return lines;
}

std::vector<std::string> dispatchCommand(Store &store, History &history, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.empty()) {
        return out;
    }
    std::string verb = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (verb == "ADD") {
        return cmdAdd(store, history, args);
    }
    if (verb == "UPD") {
        return cmdUpdate(store, history, args);
    }
    if (verb == "DEL") {
        return cmdDelete(store, history, args);
    }
    if (verb == "UNDO") {
        return cmdUndo(store, history, args);
    }
    if (verb == "SCHED") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return planLines(store.items);
    }
    if (verb == "RANK") {
        if (args.size() != 1) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        int limit = 0;
        if (!parseStrictInt(args[0], limit)) {
            out.push_back("ERR ARG");
            return out;
        }
        if (!inRange(limit, 1, 1000)) {
            out.push_back("ERR RANGE");
            return out;
        }
        return rankLines(store.items, limit);
    }
    if (verb == "STATS") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return statsLines(store.items);
    }
    out.push_back("ERR SYNTAX");
    return out;
}

int main(void) {
    Store store;
    History history;
    historyClear(history);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> produced = dispatchCommand(store, history, tokens);
        for (std::size_t i = 0; i < produced.size(); i += 1) {
            std::cout << produced[i] << "\n";
        }
    }
    return 0;
}
