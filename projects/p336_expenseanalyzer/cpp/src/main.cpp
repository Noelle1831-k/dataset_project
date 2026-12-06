#include "app.hpp"

static vector<string> dispatch(Store &store, History &hist, const vector<string> &tokens) {
    string verb = tokens[0];
    size_t argc = tokens.size() - 1;
    if (verb == "ADD" || verb == "INCOME") {
        if (argc < 2 || argc > 3) {
            throw CmdError("SYNTAX");
        }
        string category;
        if (!parseWordToken(tokens[1], category)) {
            throw CmdError("SYNTAX");
        }
        int amount = 0;
        string code;
        if (!parsePositiveToken(tokens[2], amount, code)) {
            throw CmdError(code);
        }
        bool hasNote = argc == 3;
        string note;
        if (hasNote && !parseWordToken(tokens[3], note)) {
            throw CmdError("SYNTAX");
        }
        string kind = verb == "ADD" ? "exp" : "inc";
        return {mutateAdd(store, hist, kind, category, amount, hasNote, note)};
    }
    if (verb == "DEL" || verb == "TOP" || verb == "LIMIT") {
        if (argc != 1) {
            throw CmdError("SYNTAX");
        }
        int value = 0;
        string code;
        if (!parsePositiveToken(tokens[1], value, code)) {
            throw CmdError(code);
        }
        if (verb == "DEL") {
            return {mutateDelete(store, hist, value)};
        }
        if (verb == "LIMIT") {
            return {mutateLimit(store, hist, value)};
        }
        return topK(store, value);
    }
    if (verb == "UPD") {
        if (argc != 2) {
            throw CmdError("SYNTAX");
        }
        int eid = 0;
        int amount = 0;
        string code;
        if (!parsePositiveToken(tokens[1], eid, code)) {
            throw CmdError(code);
        }
        if (!parsePositiveToken(tokens[2], amount, code)) {
            throw CmdError(code);
        }
        return {mutateUpdate(store, hist, eid, amount)};
    }
    if (verb == "UNDO" || verb == "STATS" || verb == "BALANCE") {
        if (argc != 0) {
            throw CmdError("SYNTAX");
        }
        if (verb == "UNDO") {
            return {mutateUndo(store, hist)};
        }
        if (verb == "STATS") {
            return statsLines(store, bestCategory(store));
        }
        return {balanceLine(store)};
    }
    if (verb == "LIST") {
        if (argc > 1) {
            throw CmdError("SYNTAX");
        }
        if (argc == 1) {
            string category;
            if (!parseWordToken(tokens[1], category)) {
                throw CmdError("SYNTAX");
            }
            return listLines(store, &category);
        }
        return listLines(store, nullptr);
    }
    throw CmdError("SYNTAX");
}

int main(void) {
    Store store;
    storeInit(store);
    History hist;
    historyInit(hist);
    vector<string> out;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        try {
            vector<string> produced = dispatch(store, hist, tokens);
            for (size_t i = 0; i < produced.size(); i += 1) {
                out.push_back(produced[i]);
            }
        } catch (const CmdError &err) {
            out.push_back("ERR " + err.code);
        }
    }
    for (size_t i = 0; i < out.size(); i += 1) {
        cout << out[i] << "\n";
    }
    return 0;
}
