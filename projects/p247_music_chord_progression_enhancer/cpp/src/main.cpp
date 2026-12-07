// Command router and the stdin -> stdout execution loop.

#include "app.hpp"

#include <cctype>
#include <iostream>

std::string trimLine(const std::string &line) {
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

std::vector<std::string> splitTokens(const std::string &line) {
    std::vector<std::string> out;
    std::string cur = "";
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (std::isspace((unsigned char)ch)) {
            if (!cur.empty()) {
                out.push_back(cur);
                cur = "";
            }
            continue;
        }
        cur += ch;
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

int dispatch(Store &store, History &hist, const std::vector<std::string> &toks,
             std::vector<std::string> &out) {
    if (toks.empty()) {
        return 1;
    }
    const std::string &cmd = toks[0];
    std::vector<std::string> args(toks.begin() + 1, toks.end());
    if (cmd == "LOAD") {
        out = opLoad(store, hist, args);
    } else if (cmd == "ADD") {
        out = opAdd(store, hist, args);
    } else if (cmd == "SET") {
        out = opSet(store, hist, args);
    } else if (cmd == "DEL") {
        out = opDel(store, hist, args);
    } else if (cmd == "SUGGEST") {
        out = opSuggest(store, args);
    } else if (cmd == "ANALYZE") {
        out = opAnalyze(store, args);
    } else if (cmd == "SHOW") {
        out = opShow(store, args);
    } else if (cmd == "RANK") {
        out = opRank(store, args);
    } else if (cmd == "STATS") {
        out = opStats(store, args);
    } else if (cmd == "UNDO") {
        if (!args.empty()) {
            out = std::vector<std::string>(1, "ERR SYNTAX");
        } else {
            std::string label = hist.undo(store);
            if (label.empty()) {
                out = std::vector<std::string>(1, "ERR EMPTY");
            } else {
                out = std::vector<std::string>(1, "OK UNDO " + label);
            }
        }
    } else if (cmd == "QUIT") {
        return 0;
    } else {
        out = std::vector<std::string>(1, "ERR UNKNOWN_CMD");
    }
    return 1;
}

int main() {
    Store store;
    History hist;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trimLine(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> toks = splitTokens(line);
        if (toks.empty()) {
            continue;
        }
        std::vector<std::string> out;
        int keep = dispatch(store, hist, toks, out);
        for (size_t i = 0; i < out.size(); ++i) {
            std::cout << out[i] << "\n";
        }
        if (keep == 0) {
            break;
        }
    }
    return 0;
}
