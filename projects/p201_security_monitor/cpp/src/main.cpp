#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace mon {

static std::vector<std::string> single(const std::string &line) {
    std::vector<std::string> lines;
    lines.push_back(line);
    return lines;
}

std::vector<std::string> dispatch(Store &store, Journal &journal, const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    if (cmd == "ADD") {
        MutationResult result = addFlow(store, journal, tokens);
        if (!result.error.empty()) {
            return single(result.error);
        }
        char line[128];
        std::snprintf(line, sizeof(line), "OK ADD %d %d", result.id, result.score);
        return single(std::string(line));
    }
    if (cmd == "UPD") {
        MutationResult result = updateFlow(store, journal, tokens);
        if (!result.error.empty()) {
            return single(result.error);
        }
        char line[128];
        std::snprintf(line, sizeof(line), "OK UPD %d %d", result.id, result.score);
        return single(std::string(line));
    }
    if (cmd == "DEL") {
        MutationResult result = deleteFlow(store, journal, tokens);
        if (!result.error.empty()) {
            return single(result.error);
        }
        char line[128];
        std::snprintf(line, sizeof(line), "OK DEL %d", result.id);
        return single(std::string(line));
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            return single("ERR ARGS");
        }
        UndoResult result = journalUndo(journal, store);
        if (!result.error.empty()) {
            return single(result.error);
        }
        char line[128];
        std::snprintf(line, sizeof(line), "OK UNDO %s %d %d", result.op.c_str(), result.id, result.score);
        return single(std::string(line));
    }
    if (cmd == "SHOW") {
        return showFlow(store, tokens);
    }
    if (cmd == "TOP") {
        return topFlows(store, tokens);
    }
    if (cmd == "Q") {
        return filterFlows(store, tokens);
    }
    if (cmd == "STAT") {
        if (tokens.size() != 1) {
            return single("ERR ARGS");
        }
        return single(statReport(store));
    }
    return single("ERR SYNTAX");
}

int runStream() {
    Store store;
    storeInit(store);
    Journal journal;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(store, journal, tokens);
        for (size_t i = 0; i < out.size(); ++i) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}

}  // namespace mon

int main(void) {
    return mon::runStream();
}
