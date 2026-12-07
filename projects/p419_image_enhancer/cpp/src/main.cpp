#include "app.hpp"

using namespace std;

static string handleUndo(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR BAD_ARGS";
    }
    long long count = 0;
    if (!parseIntStrict(tokens[1], count)) {
        return "ERR BAD_ARGS";
    }
    if (count < 1 || count > 100000) {
        return "ERR RANGE";
    }
    int actual = history.undo(static_cast<int>(count), store);
    return "UNDONE " + to_string(actual);
}

static string dispatch(Store &store, History &history, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "QUERY") {
        return queryExecute(store, tokens);
    }
    if (command == "UNDO") {
        return handleUndo(store, history, tokens);
    }
    return mutate(store, history, tokens);
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        cout << dispatch(store, history, tokens) << "\n";
    }
    return 0;
}
