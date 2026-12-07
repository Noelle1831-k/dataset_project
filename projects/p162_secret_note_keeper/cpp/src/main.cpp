#include "app.hpp"

#include <iostream>

static std::vector<std::string> normalize(const std::string &result) {
    std::vector<std::string> lines;
    lines.push_back(result);
    return lines;
}

static bool isExitWord(const std::string &word) {
    return word == "QUIT" || word == "EOF";
}

static std::vector<std::string> dispatch(Vault &vault, const std::vector<std::string> &tokens) {
    std::vector<std::string> empty;
    std::string head = tokens[0];
    for (std::size_t i = 0; i < head.size(); ++i) {
        char ch = head[i];
        if (ch >= 'a' && ch <= 'z') {
            head[i] = (char)(ch - 32);
        }
    }
    if (head == "BOOK") {
        return normalize(opBook(vault, tokens));
    }
    if (head == "ADD") {
        return normalize(opAdd(vault, tokens));
    }
    if (head == "EDIT") {
        return normalize(opEdit(vault, tokens));
    }
    if (head == "DEL") {
        return normalize(opDel(vault, tokens));
    }
    if (head == "FIND") {
        return opFind(vault, tokens);
    }
    if (head == "RANK") {
        return opRank(vault, tokens);
    }
    if (head == "STATS") {
        return opStats(vault, tokens);
    }
    if (head == "UNDO") {
        if (tokens.size() != 1) {
            return normalize("ERR ARG");
        }
        return normalize(undoLast(vault));
    }
    return normalize("ERR CMD");
}

int main(void) {
    Vault vault;
    std::string line;
    std::vector<std::string> tokens;
    while (std::getline(std::cin, line)) {
        tokens.clear();
        if (splitTokens(line, tokens) < 0) {
            std::cout << "ERR ARG\n";
            continue;
        }
        if (tokens.empty()) {
            continue;
        }
        if (isExitWord(tokens[0])) {
            break;
        }
        std::vector<std::string> out = dispatch(vault, tokens);
        for (std::size_t i = 0; i < out.size(); ++i) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
