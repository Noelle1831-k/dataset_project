#include "app.hpp"

static std::vector<std::string> handle(Store &store, History &hist, const std::string &cmd,
                                       const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (isMutation(cmd)) {
        lines.push_back(dispatchMutation(store, hist, cmd, args));
        return lines;
    }
    if (cmd == "SCHEDULE") {
        if (!args.empty()) {
            lines.push_back("ERR E_ARG");
            return lines;
        }
        return renderPlan(store);
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            lines.push_back("ERR E_ARG");
            return lines;
        }
        lines.push_back(hist.undo(store));
        return lines;
    }
    if (cmd == "QUERY") {
        return runQuery(store, args);
    }
    if (cmd == "STATS") {
        if (args.empty()) {
            lines.push_back(statsLine(store));
            return lines;
        }
        if (args.size() == 1 && toUpper(args[0]) == "LOAD") {
            return renderStats(store, "LOAD");
        }
        lines.push_back("ERR E_ARG");
        return lines;
    }
    if (cmd == "HIST") {
        if (!args.empty()) {
            lines.push_back("ERR E_ARG");
            return lines;
        }
        lines.push_back(histLine(store, hist));
        return lines;
    }
    if (cmd == "TOPK") {
        if (args.size() != 1) {
            lines.push_back("ERR E_ARG");
            return lines;
        }
        int val = 0;
        if (!toInt(args[0], val) || val < 0) {
            lines.push_back("ERR E_ARG");
            return lines;
        }
        std::vector<Task> picked = topK(store, val);
        lines.push_back("K " + std::to_string((int)picked.size()));
        for (int i = 0; i < (int)picked.size(); i++) {
            const Task &task = picked[i];
            std::string row = "T " + std::to_string(task.tid) + " " + task.name + " ";
            row += std::to_string(task.dur) + " " + std::to_string(task.prio) + " ";
            row += std::to_string(task.fixed);
            lines.push_back(row);
        }
        return lines;
    }
    lines.push_back("ERR E_CMD");
    return lines;
}

int main(void) {
    Store store;
    History hist;
    std::vector<std::string> out;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string cmd = toUpper(tokens[0]);
        if (cmd == "QUIT") {
            break;
        }
        std::vector<std::string> args;
        for (int i = 1; i < (int)tokens.size(); i++) {
            args.push_back(tokens[i]);
        }
        std::vector<std::string> part = handle(store, hist, cmd, args);
        for (int i = 0; i < (int)part.size(); i++) {
            out.push_back(part[i]);
        }
    }
    for (int i = 0; i < (int)out.size(); i++) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
