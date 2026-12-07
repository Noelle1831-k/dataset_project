#include "app.hpp"
#include <cctype>
#include <iostream>

static std::string dispatch(Store &store, History &hist,
                            const std::vector<std::string> &toks) {
    std::string cmd = toks[0];
    for (size_t i = 0; i < cmd.size(); ++i) {
        cmd[i] = (char)std::toupper((unsigned char)cmd[i]);
    }
    if (cmd == "CREATE") {
        return handleCreate(store, hist, toks);
    }
    if (cmd == "ADD") {
        return handleAdd(store, hist, toks);
    }
    if (cmd == "DEL") {
        return handleDel(store, hist, toks);
    }
    if (cmd == "UNDO") {
        return handleUndo(store, hist, toks);
    }
    if (cmd == "RANGE") {
        return handleRange(store, toks);
    }
    if (cmd == "LIST") {
        return handleList(store, toks);
    }
    if (cmd == "CORR") {
        return handleCorr(store, toks);
    }
    if (cmd == "STATS") {
        return handleStats(store, toks);
    }
    if (cmd == "TOP") {
        return handleTop(store, toks);
    }
    return ERR_UNKNOWN;
}

int main(void) {
    Store store;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        size_t begin = 0;
        while (begin < line.size() && (line[begin] == ' ' ||
               line[begin] == '\t' || line[begin] == '\r')) {
            begin += 1;
        }
        if (begin >= line.size()) {
            continue;
        }
        std::vector<std::string> toks = tokenize(line.substr(begin));
        if (toks.empty()) {
            continue;
        }
        std::string head = toks[0];
        for (size_t i = 0; i < head.size(); ++i) {
            head[i] = (char)std::toupper((unsigned char)head[i]);
        }
        if (head == "QUIT") {
            break;
        }
        std::cout << dispatch(store, hist, toks) << "\n";
    }
    return 0;
}
