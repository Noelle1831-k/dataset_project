#include "app.hpp"

static const char *HELP_TEXT = "ADD UPDATE DEL UNDO GET LIST TOP STATS EXT CAP QUIT";

Lines dispatchCommand(Store &store, History &hist, const Lines &tokens) {
    const std::string &name = tokens[0];
    Lines args;
    for (int i = 1; i < (int)tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    if (name == "ADD") {
        return cmdAdd(store, hist, args);
    }
    if (name == "UPDATE") {
        return cmdUpdate(store, hist, args);
    }
    if (name == "DEL") {
        return cmdDel(store, hist, args);
    }
    if (name == "CAP") {
        return cmdCap(store, hist, args);
    }
    if (name == "UNDO") {
        return cmdUndo(store, hist, args);
    }
    if (name == "GET") {
        return cmdGet(store, args);
    }
    if (name == "LIST") {
        return cmdList(store, args);
    }
    if (name == "TOP") {
        return cmdTop(store, args);
    }
    if (name == "STATS") {
        return cmdStats(store, args);
    }
    if (name == "EXT") {
        return cmdExt(store, args);
    }
    if (name == "HELP") {
        Lines help;
        help.push_back("OK " + std::string(HELP_TEXT));
        return help;
    }
    Lines bad;
    bad.push_back("ERR BAD_CMD");
    return bad;
}

int runStream(std::istream &input, std::ostream &out) {
    Store store;
    storeInit(store);
    History hist;
    historyInit(hist);
    std::string line;
    while (std::getline(input, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        Lines response = dispatchCommand(store, hist, tokens);
        for (int i = 0; i < (int)response.size(); i += 1) {
            out << response[i] << "\n";
        }
    }
    out.flush();
    return 0;
}

int main(void) {
    return runStream(std::cin, std::cout);
}
