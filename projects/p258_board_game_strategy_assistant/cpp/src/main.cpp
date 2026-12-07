#include "app.hpp"

#include <cctype>
#include <iostream>
#include <string>
#include <vector>

namespace {

void emit(const std::string &message) {
    std::cout << message << "\n";
}

void moveCommand(GameState &state, std::vector<Snapshot> &snapshots,
                 const std::vector<std::string> &args) {
    int pid = 0;
    int steps = 0;
    int invest = 0;
    if (args.size() != 3 || !parser::parseInteger(args[0], 1, 6, pid) ||
        !parser::parseInteger(args[1], 1, 6, steps) ||
        !parser::parseInteger(args[2], 0, 10, invest)) {
        emit("ERR ARG");
        return;
    }
    if (!state.initialized) {
        emit("ERR NO_GAME");
        return;
    }
    Snapshot snapshot = history::capture(state, "MOVE");
    MutationResult result = mutations::applyMove(state, pid, steps, invest);
    if (!result.ok) {
        emit(result.error);
        return;
    }
    history::push(snapshots, snapshot);
    emit("OK MOVE " + std::to_string(pid) + " " +
         std::to_string(result.plan.from) + " " +
         std::to_string(result.plan.to) + " " +
         std::to_string(result.plan.gain) + " " +
         std::to_string(result.plan.lap) + " " +
         std::to_string(result.plan.energy) + " " +
         std::to_string(result.plan.score));
}

void dropCommand(GameState &state, std::vector<Snapshot> &snapshots,
                 const std::vector<std::string> &args) {
    int pid = 0;
    if (!parser::parseSingle(args, 1, 6, pid)) {
        emit("ERR ARG");
        return;
    }
    if (!state.initialized) {
        emit("ERR NO_GAME");
        return;
    }
    Snapshot snapshot = history::capture(state, "DROP");
    MutationResult result = mutations::dropPlayer(state, pid);
    if (!result.ok) {
        emit(result.error);
        return;
    }
    history::push(snapshots, snapshot);
    emit("OK DROP " + std::to_string(pid));
}

void strategyCommand(const GameState &state, const std::vector<std::string> &args) {
    int pid = 0;
    if (!parser::parseSingle(args, 1, 6, pid)) {
        emit("ERR ARG");
        return;
    }
    if (!state.initialized) {
        emit("ERR NO_GAME");
        return;
    }
    StrategyTip tip;
    if (!ranking::chooseStrategy(state, pid, tip)) {
        emit("ERR NO_PLAYER");
        return;
    }
    emit("TIP " + std::to_string(pid) + " " + std::to_string(tip.steps) +
         " " + std::to_string(tip.invest) + " " + std::to_string(tip.score) +
         " " + std::to_string(tip.energy) + " " + tip.code);
}

void printRows(const std::vector<Player> &players) {
    for (const Player &player : players) {
        emit(query::formatRow(player));
    }
}

void queryCommand(const GameState &state, const std::vector<std::string> &args) {
    if (!state.initialized) {
        emit("ERR NO_GAME");
        return;
    }
    std::string keyword = args.empty() ? std::string() : args[0];
    for (char &letter : keyword) {
        letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    }
    if (args.size() == 1) {
        if (keyword == "ALL") {
            std::vector<Player> ordered = query::allRanked(state);
            emit("BOARD " + std::to_string(state.count()) + " " +
                 std::to_string(state.target));
            printRows(ordered);
            return;
        }
        int pid = 0;
        if (!parser::parseInteger(args[0], 1, 6, pid)) {
            emit("ERR ARG");
            return;
        }
        const Player *player = state.find(pid);
        if (player == nullptr) {
            emit("ERR NO_PLAYER");
            return;
        }
        emit("PLAYER " + std::to_string(player->pid) + " " +
             std::to_string(player->pos) + " " + std::to_string(player->energy) +
             " " + std::to_string(player->score) + " " +
             std::to_string(player->laps) + " " +
             std::to_string(player->moves));
        return;
    }
    if (args.size() == 2 && keyword == "SCORE") {
        int minimum = 0;
        if (!parser::parseInteger(args[1], -100000, 100000, minimum)) {
            emit("ERR ARG");
            return;
        }
        std::vector<Player> selected = query::scoreAtLeast(state, minimum);
        emit("RESULT " + std::to_string(selected.size()));
        printRows(selected);
        return;
    }
    if (args.size() == 2 && keyword == "TOP") {
        int amount = 0;
        if (!parser::parseInteger(args[1], 1, 6, amount)) {
            emit("ERR ARG");
            return;
        }
        std::vector<Player> selected = query::topRanked(state, amount);
        emit("RESULT " + std::to_string(selected.size()));
        printRows(selected);
        return;
    }
    emit("ERR ARG");
}

bool handleLine(GameState &state, std::vector<Snapshot> &snapshots,
                const std::string &line) {
    parser::ParsedLine parsed = parser::parseCommand(line);
    if (parsed.command.empty()) {
        return true;
    }
    if (parsed.command == "QUIT") {
        return false;
    }
    if (parsed.command == "INIT") {
        int count = 0;
        int target = 0;
        if (!parser::parsePair(parsed.args, 1, 6, 10, 500, count, target)) {
            emit("ERR ARG");
            return true;
        }
        mutations::initGame(state, count, target);
        history::clear(snapshots);
        emit("OK INIT players=" + std::to_string(count) +
             " target=" + std::to_string(target));
        return true;
    }
    if (parsed.command == "MOVE") {
        moveCommand(state, snapshots, parsed.args);
        return true;
    }
    if (parsed.command == "DROP") {
        dropCommand(state, snapshots, parsed.args);
        return true;
    }
    if (parsed.command == "STRAT") {
        strategyCommand(state, parsed.args);
        return true;
    }
    if (parsed.command == "UNDO") {
        if (!parser::hasNoArgs(parsed.args)) {
            emit("ERR ARG");
            return true;
        }
        if (!state.initialized) {
            emit("ERR NO_GAME");
            return true;
        }
        std::string action;
        if (history::undo(snapshots, state, action)) {
            emit("OK UNDO " + action);
        } else {
            emit("ERR NO_HISTORY");
        }
        return true;
    }
    if (parsed.command == "QUERY") {
        queryCommand(state, parsed.args);
        return true;
    }
    if (parsed.command == "STATS") {
        if (!parser::hasNoArgs(parsed.args)) {
            emit("ERR ARG");
            return true;
        }
        if (!state.initialized) {
            emit("ERR NO_GAME");
            return true;
        }
        emit(analytics::formatStats(analytics::computeStats(state)));
        return true;
    }
    emit("ERR UNKNOWN");
    return true;
}

}  // namespace

int main() {
    GameState state;
    std::vector<Snapshot> snapshots;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!handleLine(state, snapshots, line)) {
            break;
        }
    }
    return 0;
}
