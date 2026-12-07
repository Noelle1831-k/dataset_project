#include "app.hpp"

#include <iostream>

using namespace std;
using namespace app;

static Outcome applyMutation(Store &store, History &hist, const string &cmd,
                             const vector<string> &args) {
    vector<Ticket> snapshot = storeSnapshot(store);
    Outcome result;
    if (cmd == "CREATE") {
        result = createTicket(store, args);
    } else if (cmd == "UPDATE") {
        result = updateTicket(store, args);
    } else if (cmd == "ASSIGN") {
        result = assignTicket(store, args);
    } else if (cmd == "ESCALATE") {
        result = escalateTicket(store, args);
    } else {
        result = purgeTickets(store, args);
    }
    if (result.ok) {
        historyRecord(hist, snapshot);
    }
    return result;
}

static Outcome dispatch(Store &store, History &hist, const vector<string> &tokens) {
    const string &cmd = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "CREATE") {
        return applyMutation(store, hist, "CREATE", args);
    }
    if (cmd == "UPDATE") {
        return applyMutation(store, hist, "UPDATE", args);
    }
    if (cmd == "ASSIGN") {
        return applyMutation(store, hist, "ASSIGN", args);
    }
    if (cmd == "ESCALATE") {
        return applyMutation(store, hist, "ESCALATE", args);
    }
    if (cmd == "PURGE") {
        return applyMutation(store, hist, "PURGE", args);
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            return makeFail("ERR SYNTAX");
        }
        vector<Ticket> snapshot;
        if (!historyUndo(hist, snapshot)) {
            return makeFail("ERR UNDO_EMPTY");
        }
        storeRestore(store, snapshot);
        return makeOk("OK UNDO " + to_string(snapshot.size()));
    }
    if (cmd == "QUERY") {
        return runQuery(store, args);
    }
    if (cmd == "TOP") {
        return runTop(store, args);
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            return makeFail("ERR SYNTAX");
        }
        Outcome result;
        result.ok = true;
        result.lines = buildStats(store);
        return result;
    }
    return makeFail("ERR SYNTAX");
}

int app::runMain() {
    Store store;
    storeInit(store, MAX_TICKETS);
    History hist;
    historyInit(hist, MAX_HISTORY);
    string line;
    vector<string> tokens;
    while (getline(cin, line)) {
        tokenize(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        Outcome result = dispatch(store, hist, tokens);
        for (size_t i = 0; i < result.lines.size(); i += 1) {
            cout << result.lines[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return app::runMain();
}
