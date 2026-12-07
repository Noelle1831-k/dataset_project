#include "app.hpp"
#include <iostream>

std::string formatChar(const std::string &prefix, const Character &ch) {
    return prefix + " " + std::to_string(ch.id) + " " + ch.name + " " + ch.cls +
           " " + std::to_string(ch.power) + " " + std::to_string(ch.synergy);
}

static std::vector<std::string> runQuery(Store &store, const std::vector<std::string> &tokens) {
    QueryKind kind = queryKind(tokens);
    if (!kind.ok) {
        if (tokens.size() >= 2 && tokens[1] == "CLASS") {
            return {"ERR CLASS"};
        }
        return {"ERR ARGS"};
    }
    if (kind.mode == "party") {
        std::vector<int> ids = partyIds(store);
        std::vector<std::string> lines;
        lines.push_back("QUERY " + std::to_string(ids.size()));
        for (std::size_t i = 0; i < ids.size(); i += 1) {
            lines.push_back("P " + std::to_string(ids[i]));
        }
        return lines;
    }
    std::vector<Character> matches = byClass(store.roster, kind.cls);
    std::vector<std::string> lines;
    lines.push_back("QUERY " + std::to_string(matches.size()));
    for (std::size_t i = 0; i < matches.size(); i += 1) {
        lines.push_back(formatChar("C", matches[i]));
    }
    return lines;
}

static std::vector<std::string> runTop(Store &store, const std::vector<std::string> &tokens) {
    long long k = 0;
    if (!parseTop(tokens, k)) {
        return {"ERR ARGS"};
    }
    if (!inRange(k, 0, 999)) {
        return {"ERR RANGE"};
    }
    std::vector<Character> picked = topK(store.roster, static_cast<int>(k));
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(picked.size()));
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        lines.push_back(formatChar("T", picked[i]));
    }
    return lines;
}

std::vector<std::string> dispatch(Store &store, History &history, const std::vector<std::string> &tokens) {
    std::string cmd = tokens[0];
    if (cmd == "ADD") {
        return addCharacter(store, history, tokens);
    }
    if (cmd == "DEL") {
        return deleteCharacter(store, history, tokens);
    }
    if (cmd == "SET") {
        return updateCharacter(store, history, tokens);
    }
    if (cmd == "FORM") {
        return formParty(store, history, tokens);
    }
    if (cmd == "EVAL") {
        if (tokens.size() != 1) {
            return {"ERR ARGS"};
        }
        return evalParty(store);
    }
    if (cmd == "UNDO") {
        return undoAction(store, history, tokens);
    }
    if (cmd == "INIT") {
        if (tokens.size() != 1) {
            return {"ERR ARGS"};
        }
        store.reset();
        history.reset();
        return {"INIT OK"};
    }
    if (cmd == "QUERY") {
        return runQuery(store, tokens);
    }
    if (cmd == "TOP") {
        return runTop(store, tokens);
    }
    if (cmd == "STATS") {
        if (tokens.size() != 1) {
            return {"ERR ARGS"};
        }
        RosterStats stats = rosterStats(store.roster);
        std::string line = "STATS " + std::to_string(stats.count) + " " + std::to_string(stats.sum) +
                           " " + std::to_string(stats.mean) + " " + std::to_string(stats.low) +
                           " " + std::to_string(stats.high) + " " + std::to_string(stats.classes);
        return {line};
    }
    return {"ERR UNKNOWN"};
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens;
        if (!tokenize(line, tokens)) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> output = dispatch(store, history, tokens);
        for (std::size_t i = 0; i < output.size(); i += 1) {
            std::cout << output[i] << '\n';
        }
    }
    return 0;
}
