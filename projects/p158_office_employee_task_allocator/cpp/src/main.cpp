#include "app.hpp"
#include <iostream>

static std::vector<std::string> dispatch(Store &st, History &hist,
                                         const std::vector<std::string> &toks) {
    std::string cmd = toks[0];
    std::vector<std::string> rest(toks.begin() + 1, toks.end());
    if (cmd == "EMP") {
        return {addEmp(st, rest, hist)};
    }
    if (cmd == "TASK") {
        return {addTask(st, rest, hist)};
    }
    if (cmd == "ASSIGN") {
        return {assignTask(st, rest, hist)};
    }
    if (cmd == "MOVE") {
        return {moveTask(st, rest, hist)};
    }
    if (cmd == "PROG") {
        return {progressTask(st, rest, hist)};
    }
    if (cmd == "REPORT") {
        return report(st, rest);
    }
    if (cmd == "UNDO") {
        return {undo(st, hist)};
    }
    return {"ERR UNKNOWN"};
}

int main(void) {
    std::ios::sync_with_stdio(false);
    Store st;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(st, hist, toks);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}
