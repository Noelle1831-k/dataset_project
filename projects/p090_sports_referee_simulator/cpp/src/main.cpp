#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> initCommand(const vector<string> &tokens, Match &match) {
    if (tokens.size() != 4) {
        return {"ERR ARGS"};
    }
    int sport = sportIndex(upperWord(tokens[1]));
    if (sport < 0) {
        return {"ERR SPORT"};
    }
    const string &home = tokens[2];
    const string &away = tokens[3];
    if (!validName(home) || !validName(away) || home == away) {
        return {"ERR TEAM"};
    }
    if (match.init) {
        return {"ERR REINIT"};
    }
    match.init = true;
    match.sport = sport;
    match.teams[0] = home;
    match.teams[1] = away;
    return {"OK INIT " + upperWord(tokens[1]) + " " + home + " " + away};
}

vector<string> dispatch(const vector<string> &tokens, Match &match,
                        vector<Record> &stack) {
    string cmd = upperWord(tokens[0]);
    if (cmd == "INIT") {
        return initCommand(tokens, match);
    }
    if (cmd == "SCORE" || cmd == "FOUL") {
        if (!match.init) {
            return {"ERR NOINIT"};
        }
        if (tokens.size() != 4) {
            return {"ERR ARGS"};
        }
        vector<string> lines;
        Record record;
        bool applied = false;
        if (cmd == "SCORE") {
            applied = doScore(match, tokens[1], tokens[2], tokens[3], lines, record);
        } else {
            applied = doFoul(match, tokens[1], tokens[2], tokens[3], lines, record);
        }
        if (applied) {
            historyPush(stack, record);
        }
        return lines;
    }
    if (cmd == "UNDO") {
        if (!match.init) {
            return {"ERR NOINIT"};
        }
        if (tokens.size() != 1) {
            return {"ERR ARGS"};
        }
        return historyUndo(match, stack);
    }
    if (cmd == "STATE") {
        if (!match.init) {
            return {"ERR NOINIT"};
        }
        if (tokens.size() != 1) {
            return {"ERR ARGS"};
        }
        return stateLines(match, historyDepth(stack));
    }
    if (cmd == "TEAM") {
        if (!match.init) {
            return {"ERR NOINIT"};
        }
        if (tokens.size() != 2) {
            return {"ERR ARGS"};
        }
        return teamLines(match, tokens[1]);
    }
    if (cmd == "RANK") {
        if (!match.init) {
            return {"ERR NOINIT"};
        }
        if (tokens.size() > 2) {
            return {"ERR ARGS"};
        }
        string text = tokens.size() == 2 ? tokens[1] : "5";
        return rankLines(match, text);
    }
    if (cmd == "STATS") {
        if (!match.init) {
            return {"ERR NOINIT"};
        }
        if (tokens.size() != 1) {
            return {"ERR ARGS"};
        }
        return statsLines(match);
    }
    return {"ERR CMD"};
}

int main() {
    Match match = newMatch();
    vector<Record> stack;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperWord(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(tokens, match, stack);
        for (const string &row : lines) {
            cout << row << "\n";
        }
    }
    return 0;
}
