#include "app.hpp"

#include <iostream>

using namespace std;

static bool knownField(const string &field) {
    return field == "page" || field == "kind" || field == "color"
        || field == "label" || field == "weight";
}

static vector<string> dispatch(Store &store, const string &command,
                               const vector<string> &tokens) {
    vector<string> output;
    if (command == "CREATE") {
        if (!argCount(tokens, 6)) {
            output.push_back("ERR ARG");
            return output;
        }
        int ideaId = 0;
        int page = 0;
        int weight = 0;
        if (!parseStrict(tokens[0], 1, 9999, ideaId)) {
            output.push_back("ERR ARG");
            return output;
        }
        if (!validateIdea(tokens[1], tokens[2], tokens[3], tokens[4], tokens[5])) {
            output.push_back("ERR ARG");
            return output;
        }
        parseStrict(tokens[1], 1, 999, page);
        parseStrict(tokens[5], 1, 100, weight);
        output.push_back(doCreate(store, ideaId, page, tokens[2], tokens[3], tokens[4], weight));
        return output;
    }
    if (command == "UPDATE") {
        if (!argCount(tokens, 3)) {
            output.push_back("ERR ARG");
            return output;
        }
        int ideaId = 0;
        if (!parseStrict(tokens[0], 1, 9999, ideaId)) {
            output.push_back("ERR ARG");
            return output;
        }
        if (!knownField(tokens[1])) {
            output.push_back("ERR FIELD");
            return output;
        }
        if (!validateField(tokens[1], tokens[2])) {
            output.push_back("ERR ARG");
            return output;
        }
        output.push_back(doUpdate(store, ideaId, tokens[1], tokens[2]));
        return output;
    }
    if (command == "DELETE") {
        if (!argCount(tokens, 1)) {
            output.push_back("ERR ARG");
            return output;
        }
        int ideaId = 0;
        if (!parseStrict(tokens[0], 1, 9999, ideaId)) {
            output.push_back("ERR ARG");
            return output;
        }
        output.push_back(doDelete(store, ideaId));
        return output;
    }
    if (command == "LINK") {
        if (!argCount(tokens, 3)) {
            output.push_back("ERR ARG");
            return output;
        }
        int left = 0;
        int right = 0;
        int strength = 0;
        if (!parseStrict(tokens[0], 1, 9999, left)
                || !parseStrict(tokens[1], 1, 9999, right)
                || !parseStrict(tokens[2], 1, 9, strength)) {
            output.push_back("ERR ARG");
            return output;
        }
        output.push_back(doLink(store, left, right, strength));
        return output;
    }
    if (command == "UNDO") {
        if (!tokens.empty()) {
            output.push_back("ERR ARG");
            return output;
        }
        output.push_back(undoLast(store));
        return output;
    }
    if (command == "RANK") {
        if (!argCount(tokens, 3)) {
            output.push_back("ERR ARG");
            return output;
        }
        int page = 0;
        int limit = 0;
        if (!parseStrict(tokens[0], 1, 999, page) || !parseStrict(tokens[1], 1, 50, limit)) {
            output.push_back("ERR ARG");
            return output;
        }
        if (tokens[2] != "*" && !validKind(tokens[2])) {
            output.push_back("ERR ARG");
            return output;
        }
        return formatRank(rankPage(store, page, limit, tokens[2]));
    }
    if (command == "FIND") {
        if (!argCount(tokens, 2)) {
            output.push_back("ERR ARG");
            return output;
        }
        int page = 0;
        if (!parseStrict(tokens[0], 1, 999, page) || !isToken(tokens[1])) {
            output.push_back("ERR ARG");
            return output;
        }
        vector<Idea> matches = findMatches(store, page, tokens[1]);
        output.push_back("FIND " + to_string(matches.size()));
        for (const Idea &idea : matches) {
            output.push_back("ITEM " + to_string(idea.id) + " " + idea.label);
        }
        return output;
    }
    if (command == "STATS") {
        if (!argCount(tokens, 1)) {
            output.push_back("ERR ARG");
            return output;
        }
        int page = 0;
        if (tokens[0] != "*" && !parseStrict(tokens[0], 1, 999, page)) {
            output.push_back("ERR ARG");
            return output;
        }
        output.push_back(formatStats(store, page));
        return output;
    }
    output.push_back("ERR CMD");
    return output;
}

int main(void) {
    Store store = makeStore();
    string line;
    while (getline(cin, line)) {
        string command;
        vector<string> tokens;
        splitLine(line, command, tokens);
        if (command == "QUIT") {
            break;
        }
        if (command.empty()) {
            continue;
        }
        vector<string> output = dispatch(store, command, tokens);
        for (const string &row : output) {
            cout << row << "\n";
        }
    }
    return 0;
}
