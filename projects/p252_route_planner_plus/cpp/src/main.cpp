#include "app.hpp"

using namespace std;

static string trimLine(const string &line)
{
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin]))) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

static vector<string> tokenize(const string &line)
{
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

vector<string> dispatch(RouteStore &store, History &history,
                        const vector<string> &tokens)
{
    string command = upperText(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    vector<string> lines;
    if (command == "ADDROUTE") {
        CommandResult result = addRoute(store, history, args);
        lines.push_back(result.message);
        return lines;
    }
    if (command == "UPDROUTE") {
        CommandResult result = updateRoute(store, history, args);
        lines.push_back(result.message);
        return lines;
    }
    if (command == "DELROUTE") {
        CommandResult result = deleteRoute(store, history, args);
        lines.push_back(result.message);
        return lines;
    }
    if (command == "LIST") {
        if (args.size() != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        string mode = upperText(args[0]);
        if (!modeOk(mode)) {
            return vector<string>{"ERR MODE"};
        }
        long long limit = 0;
        string error;
        if (!parseBounded(args[1], 0, 1000000000, limit, error)) {
            return vector<string>{"ERR " + error};
        }
        for (const Route &route : selectRoutes(store, mode, limit)) {
            lines.push_back(formatRoute(route));
        }
        return lines;
    }
    if (command == "RANK") {
        if (args.size() != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        string mode = upperText(args[0]);
        if (!modeOk(mode)) {
            return vector<string>{"ERR MODE"};
        }
        long long limit = 0;
        string error;
        if (!parseBounded(args[1], 1, 100, limit, error)) {
            return vector<string>{"ERR " + error};
        }
        vector<Route> chosen = topRoutes(store, mode, static_cast<int>(limit));
        for (size_t i = 0; i < chosen.size(); ++i) {
            long long score = computeScore(chosen[i]);
            lines.push_back("RANK " + to_string(i + 1) + " " +
                            chosen[i].id + " " + to_string(score));
        }
        return lines;
    }
    if (command == "STATS") {
        if (args.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        string mode = upperText(args[0]);
        if (!modeOk(mode)) {
            return vector<string>{"ERR MODE"};
        }
        return vector<string>{statsLine(store, mode)};
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return vector<string>{"ERR SYNTAX"};
        }
        CommandResult result = undoCommand(history, store);
        return vector<string>{result.message};
    }
    return vector<string>{"ERR CMD"};
}

int main()
{
    RouteStore store;
    History history;
    string line;
    while (getline(cin, line)) {
        string cleaned = trimLine(line);
        if (cleaned.empty()) {
            continue;
        }
        vector<string> tokens = tokenize(cleaned);
        if (upperText(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> output = dispatch(store, history, tokens);
        for (const string &text : output) {
            cout << text << "\n";
        }
    }
    return 0;
}
