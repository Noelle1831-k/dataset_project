#include "app.hpp"
#include <iostream>

std::vector<std::string> handleState(State &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!state.active) {
        lines.push_back("ERR STATE");
        return lines;
    }
    if (!args.empty()) {
        lines.push_back("ERR STATE_ARGS");
        return lines;
    }
    lines.push_back("OK STATE home=" + std::to_string(teamScore(state, SIDE_HOME)) +
                    " away=" + std::to_string(teamScore(state, SIDE_AWAY)) +
                    " tick=" + std::to_string(state.tick) +
                    " events=" + std::to_string(static_cast<int>(state.events.size())) +
                    " undone=" + std::to_string(state.undone) +
                    " period=" + std::to_string(state.period));
    return lines;
}

std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens) {
    std::string verb = upperText(tokens[0]);
    std::vector<std::string> rest(tokens.begin() + 1, tokens.end());
    if (verb == "INIT") {
        return handleInit(state, rest);
    }
    if (verb == "TEAM") {
        return handleTeam(state, rest);
    }
    if (verb == "SCORE") {
        return handleScore(state, rest);
    }
    if (verb == "UNDO") {
        return handleUndo(state, rest);
    }
    if (verb == "QUERY") {
        return handleQuery(state, tokens);
    }
    if (verb == "RANK") {
        return handleRank(state, rest);
    }
    if (verb == "STATS") {
        return handleStats(state, rest);
    }
    if (verb == "STATE") {
        return handleState(state, rest);
    }
    std::vector<std::string> lines;
    lines.push_back("ERR CMD");
    return lines;
}

void runStream(const std::vector<std::string> &lines) {
    State state = newState();
    for (size_t index = 0; index < lines.size(); index += 1) {
        std::vector<std::string> tokens = tokenizeLine(lines[index]);
        if (tokens.empty()) {
            continue;
        }
        if (upperText(tokens[0]) == "QUIT") {
            return;
        }
        std::vector<std::string> out = dispatch(state, tokens);
        for (size_t row = 0; row < out.size(); row += 1) {
            printf("%s\n", out[row].c_str());
        }
    }
}

int main() {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    runStream(lines);
    return 0;
}
