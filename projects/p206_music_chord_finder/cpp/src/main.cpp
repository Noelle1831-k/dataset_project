#include "app.hpp"

#include <iostream>
#include <string>

static std::string dispatch(Store &store, const std::vector<std::string> &parts) {
    std::string command = to_upper(parts[0]);
    std::vector<std::string> args(parts.begin() + 1, parts.end());
    if (command == "SONG") {
        return cmd_song(store, args);
    }
    if (command == "ADD") {
        return cmd_add(store, args);
    }
    if (command == "DEL") {
        return cmd_del(store, args);
    }
    if (command == "UNDO") {
        return cmd_undo(store, args);
    }
    if (command == "QUERY") {
        return cmd_query(store, args);
    }
    if (command == "DETECT") {
        return cmd_detect(store, args);
    }
    if (command == "STATS") {
        return cmd_stats(store, args);
    }
    return "ERR UNKNOWN_CMD";
}

int main() {
    Store store = create_store();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        if (to_upper(parts[0]) == "QUIT") {
            break;
        }
        std::string result = dispatch(store, parts);
        std::cout << result << "\n";
    }
    return 0;
}
