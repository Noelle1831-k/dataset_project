#include "app.hpp"

#include <iostream>
#include <sstream>

static std::string upperCommand(const std::string &tok) {
    std::string out = tok;
    for (std::size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 32);
        }
    }
    return out;
}

std::vector<std::string> dispatch(Engine &eng, const std::vector<std::string> &tokens) {
    std::string cmd = upperCommand(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "UNDO") {
        if (!args.empty()) {
            return {"ERR SYNTAX"};
        }
        std::string label = undoLast(eng);
        if (label.empty()) {
            return {"ERR NO_UNDO"};
        }
        return {"OK UNDO " + label};
    }
    if (cmd == "STATE") {
        return doState(eng, args);
    }
    if (cmd == "RANK") {
        return doRank(eng, args);
    }
    if (cmd == "STATS") {
        return doStats(eng, args);
    }
    bool known = cmd == "INIT" || cmd == "CAR" || cmd == "RACE" || cmd == "STEP" ||
                 cmd == "NITRO";
    if (!known) {
        return {"ERR UNKNOWN"};
    }
    pushSnapshot(eng, cmd);
    std::vector<std::string> result;
    if (cmd == "INIT") {
        result = doInit(eng, args);
    } else if (cmd == "CAR") {
        result = doCar(eng, args);
    } else if (cmd == "RACE") {
        result = doRace(eng, args);
    } else if (cmd == "STEP") {
        result = doStep(eng, args);
    } else {
        result = doNitro(eng, args);
    }
    bool failed = !result.empty() && result[0].rfind("ERR", 0) == 0;
    if (failed) {
        dropSnapshot(eng);
    }
    return result;
}

std::vector<std::string> run(const std::string &text) {
    Engine eng = newEngine();
    std::vector<std::string> out;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line)) {
        std::vector<std::string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperCommand(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> result = dispatch(eng, tokens);
        for (std::size_t i = 0; i < result.size(); i += 1) {
            out.push_back(result[i]);
        }
    }
    return out;
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::string text;
    std::string line;
    bool first = true;
    while (std::getline(std::cin, line)) {
        if (!first) {
            text.push_back('\n');
        }
        text += line;
        first = false;
    }
    std::vector<std::string> out = run(text);
    for (std::size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << '\n';
    }
    return 0;
}
