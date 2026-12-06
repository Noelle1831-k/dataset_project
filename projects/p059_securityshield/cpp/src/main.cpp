#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

static std::vector<std::string> cmdScan(State &state,
                                        const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (!argCount(toks, 1)) {
        out.push_back("ERR ARGS");
        return out;
    }
    const std::string &devId = toks[0];
    if (!isIdent(devId)) {
        out.push_back("ERR ARGS");
        return out;
    }
    Device *dev = findDevice(state, devId);
    if (dev == NULL) {
        out.push_back("ERR NO_DEVICE");
        return out;
    }
    int score = scoreDevice(state, *dev);
    int opens = openCount(state, devId);
    int patched = patchedCount(state, devId);
    int blocked = verdictCount(state, devId, "BLOCK");
    out.push_back("SCAN " + devId + " " + std::to_string(score) + " " +
                  std::to_string(opens) + " " + std::to_string(patched) + " " +
                  std::to_string(blocked));
    return out;
}

static std::vector<std::string> cmdRank(State &state,
                                        const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (!argCount(toks, 1)) {
        out.push_back("ERR ARGS");
        return out;
    }
    int k = 0;
    if (!parseInteger(toks[0], 0, 1000, k)) {
        out.push_back("ERR RANGE");
        return out;
    }
    std::vector<std::pair<std::string, int> > pairs = rankDevices(state, k);
    out.push_back("RANK " + std::to_string(pairs.size()));
    for (size_t i = 0; i < pairs.size(); i += 1) {
        out.push_back(pairs[i].first + " " + std::to_string(pairs[i].second));
    }
    return out;
}

static std::vector<std::string> cmdList(State &state,
                                        const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (!argCount(toks, 1)) {
        out.push_back("ERR ARGS");
        return out;
    }
    const std::string &cls = toks[0];
    if (cls != "ALL" && !isClass(cls)) {
        out.push_back("ERR CLASS");
        return out;
    }
    return renderList(state, cls);
}

static std::vector<std::string> cmdOpen(State &state,
                                        const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (!argCount(toks, 1)) {
        out.push_back("ERR ARGS");
        return out;
    }
    const std::string &devId = toks[0];
    if (!isIdent(devId)) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (findDevice(state, devId) == NULL) {
        out.push_back("ERR NO_DEVICE");
        return out;
    }
    return renderOpen(state, devId);
}

static std::vector<std::string> cmdUndo(State &state,
                                        const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (!argCount(toks, 0)) {
        out.push_back("ERR ARGS");
        return out;
    }
    std::string kind = undo(state);
    if (kind.empty()) {
        out.push_back("ERR EMPTY_UNDO");
        return out;
    }
    out.push_back("OK UNDO " + kind);
    return out;
}

std::vector<std::string> dispatch(State &state,
                                  const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.empty()) {
        return out;
    }
    std::string head = tokens[0];
    std::vector<std::string> rest(tokens.begin() + 1, tokens.end());
    if (head == "DEV") {
        return cmdDev(state, rest);
    }
    if (head == "VULN") {
        return cmdVuln(state, rest);
    }
    if (head == "PATCH") {
        return cmdPatch(state, rest);
    }
    if (head == "ACCESS") {
        return cmdAccess(state, rest);
    }
    if (head == "SCAN") {
        return cmdScan(state, rest);
    }
    if (head == "RANK") {
        return cmdRank(state, rest);
    }
    if (head == "LIST") {
        return cmdList(state, rest);
    }
    if (head == "OPEN") {
        return cmdOpen(state, rest);
    }
    if (head == "STATS") {
        if (!argCount(rest, 0)) {
            out.push_back("ERR ARGS");
            return out;
        }
        return renderStats(state);
    }
    if (head == "UNDO") {
        return cmdUndo(state, rest);
    }
    out.push_back("ERR CMD");
    return out;
}

int main(void) {
    State state = newState();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(state, tokens);
        for (size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
