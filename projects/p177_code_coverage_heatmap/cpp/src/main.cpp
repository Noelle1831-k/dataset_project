#include "app.hpp"

#include <iostream>

static std::vector<std::string> dispatch(Store &storePtr, Journal &journal, const std::string &command, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (command == "ADD") {
        return handleAdd(storePtr, journal, args);
    } else if (command == "UPD") {
        return handleUpd(storePtr, journal, args);
    } else if (command == "DEL") {
        return handleDel(storePtr, journal, args);
    } else if (command == "LIST") {
        return handleList(storePtr, args);
    } else if (command == "RANK") {
        return handleRank(storePtr, args);
    } else if (command == "STATS") {
        return handleStats(storePtr, args);
    } else if (command == "HEAT") {
        return handleHeat(storePtr, args);
    } else if (command == "UNDO") {
        if (!expectArgs(args, 1, 1)) {
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        long long count = parsePositive(args[0]);
        if (count < 0) {
            lines.push_back("ERR ARG");
            return lines;
        }
        int applied = undo(storePtr, journal, count);
        lines.push_back("OK UNDO " + std::to_string(applied));
        return lines;
    }
    lines.push_back("ERR SYNTAX");
    return lines;
}

int main(void) {
    Store storePtr;
    Journal journal;
    std::string line;
    while (std::getline(std::cin, line)) {
        Parsed parsed = parseCommand(line);
        if (parsed.command.empty()) {
            continue;
        }
        if (parsed.command == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(storePtr, journal, parsed.command, parsed.args);
        for (size_t i = 0; i < lines.size(); ++i) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}
