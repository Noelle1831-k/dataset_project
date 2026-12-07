#include "app.hpp"

#include <iostream>

std::vector<std::string> handle(const std::vector<std::string> &tokens,
                                Store &store, History &history) {
    const std::string &cmd = tokens[0];
    if (cmd == "ADD") {
        if (tokens.size() != 6) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        ParseResult iid = parseId(tokens[1]);
        if (!iid.ok) {
            return std::vector<std::string>{iid.err};
        }
        ParseResult sev = parseSev(tokens[2]);
        if (!sev.ok) {
            return std::vector<std::string>{sev.err};
        }
        ParseResult risk = parseRisk(tokens[3]);
        if (!risk.ok) {
            return std::vector<std::string>{risk.err};
        }
        ParseResult asset = parseAsset(tokens[4]);
        if (!asset.ok) {
            return std::vector<std::string>{asset.err};
        }
        ParseResult state = parseState(tokens[5]);
        if (!state.ok) {
            return std::vector<std::string>{state.err};
        }
        return std::vector<std::string>{
            doAdd(store, history, iid.value, sev.value, risk.value,
                  asset.text, state.text)
        };
    }
    if (cmd == "UPDATE") {
        if (tokens.size() != 5) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        ParseResult iid = parseId(tokens[1]);
        if (!iid.ok) {
            return std::vector<std::string>{iid.err};
        }
        ParseResult sev = parseSev(tokens[2]);
        if (!sev.ok) {
            return std::vector<std::string>{sev.err};
        }
        ParseResult risk = parseRisk(tokens[3]);
        if (!risk.ok) {
            return std::vector<std::string>{risk.err};
        }
        ParseResult state = parseState(tokens[4]);
        if (!state.ok) {
            return std::vector<std::string>{state.err};
        }
        return std::vector<std::string>{
            doUpdate(store, history, iid.value, sev.value, risk.value, state.text)
        };
    }
    if (cmd == "DEL") {
        if (tokens.size() != 2) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        ParseResult iid = parseId(tokens[1]);
        if (!iid.ok) {
            return std::vector<std::string>{iid.err};
        }
        return std::vector<std::string>{doDelete(store, history, iid.value)};
    }
    if (cmd == "QUERY") {
        if (tokens.size() != 3) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        ParseResult state = parseFilterState(tokens[1]);
        if (!state.ok) {
            return std::vector<std::string>{state.err};
        }
        ParseResult low = parseRisk(tokens[2]);
        if (!low.ok) {
            return std::vector<std::string>{low.err};
        }
        return cmdQuery(store, state.text, low.value);
    }
    if (cmd == "SCAN") {
        if (tokens.size() != 3) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        ParseResult asset = parseAsset(tokens[1]);
        if (!asset.ok) {
            return std::vector<std::string>{asset.err};
        }
        ParseResult low = parseRisk(tokens[2]);
        if (!low.ok) {
            return std::vector<std::string>{low.err};
        }
        return cmdScan(store, asset.text, low.value);
    }
    if (cmd == "TOP") {
        if (tokens.size() != 2) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        long long k = 0;
        if (!parseSignedInt(tokens[1], k)) {
            return std::vector<std::string>{"ERR ARG"};
        }
        if (k < 0 || k > 1000000) {
            return std::vector<std::string>{"ERR RANGE"};
        }
        return cmdTop(store, static_cast<int>(k));
    }
    if (cmd == "STATS") {
        if (tokens.size() != 1) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return cmdStats(store);
    }
    if (cmd == "ALERTS") {
        if (tokens.size() != 1) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return cmdAlerts(store);
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return std::vector<std::string>{history.undo(store)};
    }
    return std::vector<std::string>{"ERR SYNTAX"};
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> lines = handle(tokens, store, history);
        for (const std::string &text : lines) {
            std::cout << text << "\n";
        }
    }
    return 0;
}
