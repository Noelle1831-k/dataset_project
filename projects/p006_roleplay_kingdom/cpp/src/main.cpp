#include "app.hpp"

#include <iostream>

namespace {

const char *JOURNALED[] = {"BUILD", "RECRUIT", "RAID", "TICK"};

bool isJournaled(const std::string &verb) {
    for (int index = 0; index < 4; ++index) {
        if (verb == JOURNALED[index]) {
            return true;
        }
    }
    return false;
}

}  // namespace

static std::string reportCommand(State &state, const std::vector<std::string> &args) {
    if (args.empty()) {
        return "ERR SUBCOMMAND";
    }
    const std::string &sub = args[0];
    std::vector<std::string> rest(args.begin() + 1, args.end());
    if (sub == "STATE") {
        if (!rest.empty()) {
            return "ERR ARGS";
        }
        return "STATE " + std::to_string(state.turn) + " " + std::to_string(state.gold) +
               " " + std::to_string(state.food) + " " + std::to_string(state.wood) +
               " " + std::to_string(state.stone) + " " + std::to_string(state.army) +
               " " + std::to_string(structureCount(state)) + " " +
               std::to_string(state.wins) + " " + std::to_string(state.territories) +
               " " + std::to_string(prestige(state));
    }
    if (sub == "TOP") {
        if (rest.size() != 1) {
            return "ERR ARGS";
        }
        long long limit = 0;
        std::string code = parseIntCode(rest[0], 1, 256, limit);
        if (!code.empty()) {
            return code;
        }
        return renderRanking(state, limit);
    }
    if (sub == "QUERY") {
        Filter filter = parseFilter(rest);
        if (!filter.code.empty()) {
            return filter.code;
        }
        std::vector<Structure> rows = selectStructures(state, filter.kind, filter.floor);
        std::string output;
        for (std::size_t index = 0; index < rows.size(); ++index) {
            if (!output.empty()) {
                output += "\n";
            }
            output += buildRow(rows[index], state.turn);
        }
        if (!output.empty()) {
            output += "\n";
        }
        output += "COUNT " + std::to_string(static_cast<long long>(rows.size()));
        return output;
    }
    if (sub == "STATS") {
        if (!rest.empty()) {
            return "ERR ARGS";
        }
        return summarizeState(state);
    }
    return "ERR SUBCOMMAND";
}

std::string handle(State &state, History &journal, const std::vector<std::string> &tokens) {
    const std::string &verb = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (verb == "INIT") {
        journal.clear();
        return doInit(state, args);
    }
    if (!state.initialized) {
        return "ERR NO_INIT";
    }
    if (isJournaled(verb)) {
        journal.push(state);
        if (verb == "BUILD") {
            return doBuild(state, args);
        }
        if (verb == "RECRUIT") {
            return doRecruit(state, args);
        }
        if (verb == "RAID") {
            return doRaid(state, args);
        }
        return doTick(state, args);
    }
    if (verb == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        if (!journal.undo(state)) {
            return "ERR NO_HISTORY";
        }
        return "OK UNDO " + std::to_string(state.turn);
    }
    if (verb == "REPORT") {
        return reportCommand(state, args);
    }
    return "ERR UNKNOWN_COMMAND";
}

int run(std::istream &input) {
    State state = {};
    History journal;
    std::string line;
    while (std::getline(input, line)) {
        if (isBlank(line)) {
            continue;
        }
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::cout << handle(state, journal, tokens) << "\n";
    }
    return 0;
}

int main() {
    std::ios::sync_with_stdio(false);
    return run(std::cin);
}
