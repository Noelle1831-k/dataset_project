#include "app.hpp"

namespace {

bool isKnownVerb(const std::string &verb) {
    if (verb == "INIT" || verb == "PLACE" || verb == "MOVE") {
        return true;
    }
    if (verb == "UNDO" || verb == "QUERY" || verb == "PATH") {
        return true;
    }
    if (verb == "RANK" || verb == "STATS" || verb == "QUIT") {
        return true;
    }
    return false;
}

std::string handleInit(Board &board, History &hist,
                       const std::vector<std::string> &tokens) {
    std::vector<int> args;
    if (!parseArgs(std::vector<std::string>(tokens.begin() + 1, tokens.end()),
                   3, args)) {
        return "ERR ARGS";
    }
    int scenario = args[0];
    int rows = args[1];
    int cols = args[2];
    if (scenario < SCENARIO_MIN || scenario > SCENARIO_MAX) {
        return "ERR RANGE";
    }
    if (!validDimension(rows, MAX_ROWS)) {
        return "ERR RANGE";
    }
    if (!validDimension(cols, MAX_COLS)) {
        return "ERR RANGE";
    }
    initBoard(board, scenario, rows, cols);
    hist.clear();
    return "OK INIT " + std::to_string(scenario) + " " + std::to_string(rows) +
           " " + std::to_string(cols) + " " + std::to_string(board.energy);
}

std::string dispatch(Board &board, History &hist,
                     const std::vector<std::string> &tokens) {
    std::string verb = verbOf(tokens);
    if (!isKnownVerb(verb)) {
        return "ERR CMD";
    }
    if (verb == "INIT") {
        return handleInit(board, hist, tokens);
    }
    if (board.rows <= 0 || board.cols <= 0) {
        return "ERR NOINIT";
    }
    std::vector<int> args;
    if (verb == "PLACE") {
        if (!parseArgs(std::vector<std::string>(tokens.begin() + 1,
                                               tokens.end()), 3, args)) {
            return "ERR ARGS";
        }
        return doPlace(board, hist, args[0], args[1], args[2]);
    }
    if (verb == "MOVE") {
        if (!parseArgs(std::vector<std::string>(tokens.begin() + 1,
                                               tokens.end()), 2, args)) {
            return "ERR ARGS";
        }
        return doMove(board, hist, args[0], args[1]);
    }
    if (verb == "UNDO") {
        if (tokens.size() != 1) {
            return "ERR ARGS";
        }
        return hist.undo(board);
    }
    if (verb == "QUERY") {
        if (!parseArgs(std::vector<std::string>(tokens.begin() + 1,
                                               tokens.end()), 4, args)) {
            return "ERR ARGS";
        }
        return rangeQuery(board, args[0], args[1], args[2], args[3]);
    }
    if (verb == "PATH") {
        if (!parseArgs(std::vector<std::string>(tokens.begin() + 1,
                                               tokens.end()), 2, args)) {
            return "ERR ARGS";
        }
        return shortestPath(board, args[0], args[1]);
    }
    if (verb == "RANK") {
        if (!parseArgs(std::vector<std::string>(tokens.begin() + 1,
                                               tokens.end()), 1, args)) {
            return "ERR ARGS";
        }
        return rankQuery(board, args[0]);
    }
    if (tokens.size() != 1) {
        return "ERR ARGS";
    }
    return statsLine(board);
}

}  // namespace

int main() {
    Board board;
    History hist;
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (verbOf(tokens) == "QUIT") {
            break;
        }
        std::cout << dispatch(board, hist, tokens) << "\n";
    }
    return 0;
}
