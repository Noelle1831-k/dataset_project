#include "app.hpp"

static std::vector<std::string> unknown_command() {
    std::vector<std::string> out;
    out.push_back("ERR CMD");
    return out;
}

static std::vector<std::string> dispatch(
    Store &st, History &hist, const std::vector<std::string> &toks) {
    std::string verb = commandName(toks[0]);
    if (verb == "SUITE") {
        return cmdSuite(st, hist, toks);
    } else if (verb == "CASE") {
        return cmdCase(st, hist, toks);
    } else if (verb == "UPDATE") {
        return cmdUpdate(st, hist, toks);
    } else if (verb == "DEL") {
        return cmdDel(st, hist, toks);
    } else if (verb == "UNDO") {
        return cmdUndo(st, hist, toks);
    } else if (verb == "QUERY") {
        return cmdQuery(st, hist, toks);
    } else if (verb == "SCHEDULE") {
        return cmdSchedule(st, hist, toks);
    } else if (verb == "RANK") {
        return cmdRank(st, hist, toks);
    } else if (verb == "STATS") {
        return cmdStats(st, hist, toks);
    }
    return unknown_command();
}

int run(std::istream &in) {
    Store st;
    History hist;
    std::string line;
    std::string buffer;
    while (std::getline(in, line)) {
        std::vector<std::string> toks = splitLine(line);
        if (toks.empty()) {
            continue;
        }
        if (commandName(toks[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> rows = dispatch(st, hist, toks);
        for (size_t i = 0; i < rows.size(); ++i) {
            buffer += rows[i];
            buffer += '\n';
        }
    }
    if (!buffer.empty()) {
        std::cout << buffer;
    }
    return 0;
}

int main() {
    return run(std::cin);
}
