#include "app.hpp"

#include <cctype>
#include <iostream>

static std::string trim_line(const std::string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && std::isspace((unsigned char)line[begin])) {
        begin += 1;
    }
    while (end > begin && std::isspace((unsigned char)line[end - 1])) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

int main(void) {
    Store store;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        if (line == "QUIT") {
            break;
        }
        std::vector<std::string> args;
        if (!tokenize_line(line, args)) {
            continue;
        }
        std::string result;
        if (args[0] == "ADD") {
            result = cmd_add(store, args);
        } else if (args[0] == "UPD") {
            result = cmd_upd(store, args);
        } else if (args[0] == "DEL") {
            result = cmd_del(store, args);
        } else if (args[0] == "GEN") {
            result = cmd_gen(store, args);
        } else if (args[0] == "SHOW") {
            result = cmd_show(store, args);
        } else if (args[0] == "LIST") {
            result = cmd_list(store, args);
        } else if (args[0] == "STATS") {
            result = cmd_stats(store, args);
        } else if (args[0] == "UNDO") {
            result = cmd_undo(store, args);
        } else {
            result = "ERR CMD";
        }
        std::cout << result << "\n";
    }
    return 0;
}
