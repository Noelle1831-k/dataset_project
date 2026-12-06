#include "app.hpp"

#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Engine {
    Store store;
    History history;
    std::string err;
    std::vector<std::string> lines;
    void reset_reply();
    bool handle(const std::vector<std::string> &tokens);
    bool cmd_add_member(const std::vector<std::string> &tokens);
    bool cmd_add_task(const std::vector<std::string> &tokens);
    bool cmd_assign(const std::vector<std::string> &tokens);
    bool cmd_start(const std::vector<std::string> &tokens);
    bool cmd_complete(const std::vector<std::string> &tokens);
};

void Engine::reset_reply() {
    err = "";
    lines.clear();
}

bool Engine::handle(const std::vector<std::string> &tokens) {
    reset_reply();
    const std::string &cmd = tokens[0];
    if (cmd == "INIT") {
        if (tokens.size() != 2) {
            err = "SYNTAX";
            return false;
        }
        long long budget = 0;
        if (!parse_non_negative(tokens[1], budget)) {
            err = "ARG";
            return false;
        }
        store.reset(budget);
        history.clear();
        lines.push_back("OK");
        return true;
    }
    if (cmd == "ADD_MEMBER") {
        return cmd_add_member(tokens);
    }
    if (cmd == "ADD_TASK") {
        return cmd_add_task(tokens);
    }
    if (cmd == "ASSIGN") {
        return cmd_assign(tokens);
    }
    if (cmd == "START") {
        return cmd_start(tokens);
    }
    if (cmd == "COMPLETE") {
        return cmd_complete(tokens);
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            err = "SYNTAX";
            return false;
        }
        err = history.undo(store);
        if (err.empty()) {
            lines.push_back("OK");
        }
        return err.empty();
    }
    if (cmd == "QUERY") {
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        err = query_dispatch(store, args, lines);
        return err.empty();
    }
    if (cmd == "RANK") {
        if (tokens.size() != 3) {
            err = "SYNTAX";
            return false;
        }
        long long limit = 0;
        if (!parse_non_negative(tokens[2], limit)) {
            err = "ARG";
            return false;
        }
        err = rank_dispatch(store, tokens[1], static_cast<int>(limit), lines);
        return err.empty();
    }
    if (cmd == "STATS") {
        if (tokens.size() != 1) {
            err = "SYNTAX";
            return false;
        }
        err = stats_report(store, lines);
        return err.empty();
    }
    err = "UNKNOWN";
    return false;
}

bool Engine::cmd_add_member(const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        err = "SYNTAX";
        return false;
    }
    std::string ident;
    std::string skill;
    int rate = 0;
    if (!parse_ident(tokens[1], ident) || !parse_ident(tokens[2], skill) || !parse_positive(tokens[3], rate)) {
        err = "ARG";
        return false;
    }
    err = add_member(store, ident, skill, rate);
    if (!err.empty()) {
        return false;
    }
    history.record_add_member(ident);
    lines.push_back("OK " + ident);
    return true;
}

bool Engine::cmd_add_task(const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        err = "SYNTAX";
        return false;
    }
    std::string ident;
    std::string skill;
    int duration = 0;
    int priority = 0;
    if (!parse_ident(tokens[1], ident) || !parse_ident(tokens[2], skill)) {
        err = "ARG";
        return false;
    }
    if (!parse_positive(tokens[3], duration) || !parse_priority(tokens[4], priority)) {
        err = "ARG";
        return false;
    }
    std::string dep = tokens[5];
    if (dep != "-" && !parse_ident(dep, dep)) {
        err = "ARG";
        return false;
    }
    err = add_task(store, ident, skill, duration, priority, dep);
    if (!err.empty()) {
        return false;
    }
    history.record_add_task(ident);
    lines.push_back("OK " + ident);
    return true;
}

bool Engine::cmd_assign(const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        err = "SYNTAX";
        return false;
    }
    std::string task_id;
    std::string member_id;
    if (!parse_ident(tokens[1], task_id) || !parse_ident(tokens[2], member_id)) {
        err = "ARG";
        return false;
    }
    err = assign(store, task_id, member_id);
    if (!err.empty()) {
        return false;
    }
    history.record_assign(task_id, member_id);
    lines.push_back("OK");
    return true;
}

bool Engine::cmd_start(const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        err = "SYNTAX";
        return false;
    }
    std::string task_id;
    if (!parse_ident(tokens[1], task_id)) {
        err = "ARG";
        return false;
    }
    err = start(store, task_id);
    if (!err.empty()) {
        return false;
    }
    std::map<std::string, Task>::iterator it = store.tasks.find(task_id);
    long long cost = it->second.cost;
    long long duration = it->second.duration;
    history.record_start(task_id, it->second.member, cost, duration);
    lines.push_back("OK");
    return true;
}

bool Engine::cmd_complete(const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        err = "SYNTAX";
        return false;
    }
    std::string task_id;
    if (!parse_ident(tokens[1], task_id)) {
        err = "ARG";
        return false;
    }
    err = complete(store, task_id);
    if (!err.empty()) {
        return false;
    }
    std::map<std::string, Task>::iterator it = store.tasks.find(task_id);
    history.record_complete(task_id, it->second.member);
    lines.push_back("OK");
    return true;
}

int main(void) {
    Engine engine;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        bool ok = engine.handle(tokens);
        if (!ok) {
            std::cout << "ERR " << engine.err << "\n";
        } else {
            for (std::size_t index = 0; index < engine.lines.size(); index += 1) {
                std::cout << engine.lines[index] << "\n";
            }
        }
    }
    return 0;
}
