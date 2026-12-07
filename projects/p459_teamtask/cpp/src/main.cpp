#include "app.hpp"

#include <iostream>

std::string handle_line(Store &store, const std::string &cmd, const std::vector<std::string> &args) {
    if (cmd == "UNDO") {
        return undo(store);
    }
    if (cmd == "NOW") {
        if (args.size() != 1) {
            return "ERR ARG";
        }
        int day = 0;
        if (!parse_int(args[0], day)) {
            return "ERR ARG";
        }
        if (!in_range(day, 0, 100000)) {
            return "ERR RANGE";
        }
        store.now = day;
        return "OK NOW " + std::to_string(day);
    }
    if (cmd == "MEMBER") {
        return cmd_member(store, args);
    }
    if (cmd == "TASK") {
        return cmd_task(store, args);
    }
    if (cmd == "ASSIGN") {
        return cmd_assign(store, args);
    }
    if (cmd == "LOG") {
        return cmd_log(store, args);
    }
    if (cmd == "STATUS") {
        return cmd_status(store, args);
    }
    if (cmd == "DEL") {
        return cmd_del(store, args);
    }
    if (cmd == "LIST") {
        return cmd_list(store, args);
    }
    if (cmd == "RANK") {
        return cmd_rank(store, args);
    }
    if (cmd == "STATS") {
        return cmd_stats(store, args);
    }
    return "ERR CMD";
}

int main(void) {
    Store store = new_store();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string cmd;
        std::vector<std::string> args;
        if (!split_command(line, cmd, args)) {
            continue;
        }
        if (cmd == "QUIT") {
            break;
        }
        std::cout << handle_line(store, cmd, args) << std::endl;
    }
    return 0;
}
