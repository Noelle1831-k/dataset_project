#include "app.hpp"

using namespace std;

static string upperText(string value) {
    transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(toupper(ch));
    });
    return value;
}

static string lowerText(string value) {
    transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(tolower(ch));
    });
    return value;
}

static CommandResult dispatch(GameState &state, History &history,
                              const vector<string> &tokens) {
    string command = upperText(tokens[0]);
    if (command == "INIT") {
        requireCount(tokens, 0);
        storeInit(state);
        historyClear(history);
        return {"OK INIT", false};
    }
    if (command == "ADD") {
        requireCount(tokens, 4);
        if (!validName(tokens[1]) || !validName(tokens[2])) {
            throw CommandError("BAD_ID");
        }
        int difficulty = boundedInteger(tokens[3], 1, 100);
        int value = boundedInteger(tokens[4], 0, 10000);
        return {addTarget(state, history, tokens[1], tokens[2], difficulty, value), false};
    }
    if (command == "UPDATE") {
        requireCount(tokens, 3);
        if (!validName(tokens[1])) {
            throw CommandError("BAD_ID");
        }
        return {updateTarget(state, history, tokens[1], tokens[2], tokens[3]), false};
    }
    if (command == "REMOVE") {
        requireCount(tokens, 1);
        if (!validName(tokens[1])) {
            throw CommandError("BAD_ID");
        }
        return {removeTarget(state, history, tokens[1]), false};
    }
    if (command == "STRIKE") {
        requireCount(tokens, 3);
        if (!validName(tokens[1])) {
            throw CommandError("BAD_ID");
        }
        int power = boundedInteger(tokens[2], 1, 100);
        int stealth = boundedInteger(tokens[3], 0, 100);
        return {strikeTarget(state, history, tokens[1], power, stealth), false};
    }
    if (command == "UNDO") {
        requireCount(tokens, 0);
        if (!historyUndo(history, state)) {
            throw CommandError("NO_HISTORY");
        }
        return {"OK UNDO " + to_string(historyDepth(history)), false};
    }
    if (command == "QUERY") {
        requireCount(tokens, 3);
        if (tokens[1] != "-" && !validName(tokens[1])) {
            throw CommandError("BAD_ID");
        }
        string status = lowerText(tokens[2]);
        if (status != "-" && status != "active" && status != "down") {
            throw CommandError("BAD_FIELD");
        }
        int minimum = boundedInteger(tokens[3], 0, 10000);
        return {runQuery(state, tokens[1], status, minimum), false};
    }
    if (command == "RANK") {
        requireCount(tokens, 1);
        int limit = boundedInteger(tokens[1], 1, 100);
        return {runRank(state, limit), false};
    }
    if (command == "STATS") {
        requireCount(tokens, 0);
        return {statsLine(state), false};
    }
    if (command == "QUIT") {
        requireCount(tokens, 0);
        return {"OK QUIT", true};
    }
    throw CommandError("BAD_CMD");
}

int main(void) {
    GameState state;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        try {
            CommandResult result = dispatch(state, history, tokens);
            cout << result.text << "\n";
            if (result.quit) {
                break;
            }
        } catch (const CommandError &error) {
            cout << "ERR " << error.code << "\n";
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
