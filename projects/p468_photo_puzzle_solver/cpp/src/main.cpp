#include "app.hpp"

using namespace std;

static string handleAdd(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return "ERR ARGS";
    }
    const string &puzzleId = tokens[1];
    const string &category = tokens[2];
    if (!parser::validId(puzzleId) || !parser::validCategory(category)) {
        return "ERR ARG";
    }
    int rows = 0;
    int cols = 0;
    int seed = 0;
    if (!parser::toInt(tokens[3], rows) || !parser::inRange(rows, 1, MAX_SIDE)) {
        return "ERR ARG";
    }
    if (!parser::toInt(tokens[4], cols) || !parser::inRange(cols, 1, MAX_SIDE)) {
        return "ERR ARG";
    }
    if (rows * cols > MAX_CELLS) {
        return "ERR DOMAIN";
    }
    if (!parser::toInt(tokens[5], seed) || !parser::inRange(seed, 0, 1000000)) {
        return "ERR ARG";
    }
    if (store.exists(puzzleId)) {
        return "ERR EXISTS";
    }
    Puzzle puzzle(puzzleId, category, rows, cols, seed);
    store.add(puzzle);
    Puzzle *created = store.get(puzzleId);
    return "ADD " + puzzleId + " " + to_string(created->n) + " " +
           to_string(analytics::completionPct(created));
}

static string handleSwap(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARGS";
    }
    Puzzle *puzzle = store.get(tokens[1]);
    if (puzzle == nullptr) {
        return "ERR NOT_FOUND";
    }
    int first = 0;
    int second = 0;
    if (!parser::toInt(tokens[2], first) || !parser::inRange(first, 0, puzzle->n - 1)) {
        return "ERR RANGE";
    }
    if (!parser::toInt(tokens[3], second) || !parser::inRange(second, 0, puzzle->n - 1)) {
        return "ERR RANGE";
    }
    if (first == second) {
        return "ERR SAME";
    }
    mutations::swapSlots(puzzle, first, second);
    return "SWAP " + puzzle->id + " " + to_string(analytics::completionPct(puzzle));
}

static string handleRotate(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARGS";
    }
    Puzzle *puzzle = store.get(tokens[1]);
    if (puzzle == nullptr) {
        return "ERR NOT_FOUND";
    }
    int slot = 0;
    int degrees = 0;
    if (!parser::toInt(tokens[2], slot) || !parser::inRange(slot, 0, puzzle->n - 1)) {
        return "ERR RANGE";
    }
    if (!parser::toInt(tokens[3], degrees) ||
        (degrees != 90 && degrees != 180 && degrees != 270)) {
        return "ERR ARG";
    }
    mutations::rotatePiece(puzzle, slot, degrees);
    return "ROTATE " + puzzle->id + " " + to_string(analytics::completionPct(puzzle));
}

static string handleHint(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    Puzzle *puzzle = store.get(tokens[1]);
    if (puzzle == nullptr) {
        return "ERR NOT_FOUND";
    }
    Hint hint = mutations::findHint(puzzle);
    if (hint.kind == "rotate") {
        return "HINT ROTATE " + to_string(hint.first) + " " + to_string(hint.gain);
    }
    if (hint.kind == "swap") {
        return "HINT SWAP " + to_string(hint.first) + " " + to_string(hint.second) +
               " " + to_string(hint.gain);
    }
    return "HINT NONE";
}

static string handleSolve(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    Puzzle *puzzle = store.get(tokens[1]);
    if (puzzle == nullptr) {
        return "ERR NOT_FOUND";
    }
    int moves = mutations::solvePuzzle(puzzle);
    return "SOLVE " + puzzle->id + " " + to_string(moves) + " " +
           to_string(analytics::completionPct(puzzle));
}

static string handleUndo(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARGS";
    }
    Puzzle *puzzle = store.get(tokens[1]);
    if (puzzle == nullptr) {
        return "ERR NOT_FOUND";
    }
    int steps = 0;
    if (!parser::toInt(tokens[2], steps) || !parser::inRange(steps, 0, 100000)) {
        return "ERR ARG";
    }
    if (steps > static_cast<int>(puzzle->history.size())) {
        return "ERR RANGE";
    }
    history::undo(puzzle, steps);
    return "UNDO " + puzzle->id + " " + to_string(steps) + " " +
           to_string(analytics::completionPct(puzzle));
}

static string handleList(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2 && tokens.size() != 3) {
        return "ERR ARGS";
    }
    const string &category = tokens[1];
    if (category != "*" && !parser::validCategory(category)) {
        return "ERR ARG";
    }
    int limit = -1;
    if (tokens.size() == 3) {
        if (!parser::toInt(tokens[2], limit) || !parser::inRange(limit, 0, 100)) {
            return "ERR ARG";
        }
    }
    vector<string> lines = query::listLines(store, category, limit);
    string result;
    for (int index = 0; index < static_cast<int>(lines.size()); index += 1) {
        if (index > 0) {
            result += "\n";
        }
        result += lines[index];
    }
    return result;
}

static string handleStats(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return "ERR ARGS";
    }
    return analytics::statsLine(store);
}

static string dispatch(Store &store, const string &line) {
    vector<string> tokens = parser::tokenize(line);
    if (tokens.empty()) {
        return "";
    }
    const string &command = tokens[0];
    if (command == "ADD") {
        return handleAdd(store, tokens);
    }
    if (command == "SWAP") {
        return handleSwap(store, tokens);
    }
    if (command == "ROTATE") {
        return handleRotate(store, tokens);
    }
    if (command == "HINT") {
        return handleHint(store, tokens);
    }
    if (command == "SOLVE") {
        return handleSolve(store, tokens);
    }
    if (command == "UNDO") {
        return handleUndo(store, tokens);
    }
    if (command == "LIST") {
        return handleList(store, tokens);
    }
    if (command == "STATS") {
        return handleStats(store, tokens);
    }
    return "ERR UNKNOWN_CMD";
}

int main(void) {
    Store store;
    string raw;
    while (getline(cin, raw)) {
        string line = parser::trim(raw);
        if (line.empty()) {
            continue;
        }
        vector<string> tokens = parser::tokenize(line);
        if (!tokens.empty() && tokens[0] == "QUIT") {
            break;
        }
        string result = dispatch(store, line);
        if (!result.empty()) {
            cout << result << "\n";
        }
    }
    return 0;
}
