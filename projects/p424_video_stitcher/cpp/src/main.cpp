#include "app.hpp"
#include <iostream>

std::string dispatch(Store *st, History *hist, const std::vector<std::string> &parts) {
    std::string verb = parts[0];
    std::vector<std::string> args(parts.begin() + 1, parts.end());
    if (verb == "ADD") {
        return cmdAdd(st, hist, args);
    }
    if (verb == "IMPORT") {
        return cmdImport(st, hist, args);
    }
    if (verb == "SET") {
        return cmdSet(st, hist, args);
    }
    if (verb == "DEL") {
        return cmdDel(st, hist, args);
    }
    if (verb == "MOVE") {
        return cmdMove(st, hist, args);
    }
    if (verb == "QUERY") {
        return cmdQuery(st, args);
    }
    if (verb == "RANK") {
        return cmdRank(st, args);
    }
    if (verb == "STATS") {
        if (!args.empty()) {
            return err("ARGS");
        }
        return cmdStats(st);
    }
    if (verb == "UNDO") {
        if (!args.empty()) {
            return err("ARGS");
        }
        return histUndo(hist, st);
    }
    if (verb == "LIST") {
        int start = 0;
        int count = 0;
        std::string code = parseSliceArgs(args, &start, &count);
        if (!code.empty()) {
            return err(code);
        }
        return cmdList(st, start, count);
    }
    return err("UNKNOWN");
}

int main(void) {
    Store st;
    storeInit(&st);
    History hist;
    histInit(&hist, 64);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT") {
            break;
        }
        std::string out = dispatch(&st, &hist, parts);
        std::cout << out << "\n";
    }
    return 0;
}
