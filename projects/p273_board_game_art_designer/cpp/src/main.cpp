#include "app.hpp"

using namespace std;
using namespace artstudio;

static vector<string> splitWords(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

static string upperText(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

static vector<string> dispatch(Store &store, History &history,
                               const vector<string> &tokens) {
    string command = upperText(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        return addAsset(store, history, args);
    }
    if (command == "UPDATE") {
        return updateAsset(store, history, args);
    }
    if (command == "DELETE") {
        return deleteAsset(store, history, args);
    }
    if (command == "UNDO") {
        return undoCommands(store, history, args);
    }
    if (command == "QUERY") {
        return queryAssets(store, args);
    }
    if (command == "RANK") {
        return rankAssets(store, args);
    }
    if (command == "STATS") {
        return statsCommand(store, args);
    }
    return {"ERR CMD"};
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitWords(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperText(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> output;
        try {
            output = dispatch(store, history, tokens);
        } catch (...) {
            output = {"ERR ARG"};
        }
        for (const string &item : output) {
            cout << item << "\n";
        }
    }
    return 0;
}
