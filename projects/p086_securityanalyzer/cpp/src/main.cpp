#include "app.hpp"

using namespace std;

vector<string> dispatch(Store &store, UndoStack &hist, const vector<string> &tokens) {
    vector<string> out;
    string cmd = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "ASSET") {
        out.push_back(cmdAsset(store, hist, args));
        return out;
    }
    if (cmd == "VULN") {
        out.push_back(cmdVuln(store, hist, args));
        return out;
    }
    if (cmd == "PATCH") {
        out.push_back(cmdPatch(store, hist, args));
        return out;
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        out.push_back(hist.undo(store));
        return out;
    }
    if (cmd == "LIST") {
        if (args.size() != 1) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        int minSev = 0;
        if (!parseBounded(args[0], 0, 4, minSev)) {
            out.push_back("ERR ARG");
            return out;
        }
        return listFindings(store, minSev);
    }
    if (cmd == "RANK") {
        if (args.size() != 1) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        int k = 0;
        if (!parseBounded(args[0], 1, 1000000, k)) {
            out.push_back("ERR ARG");
            return out;
        }
        return rankAssets(store, k);
    }
    if (cmd == "AUDIT") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        out.push_back(auditSummary(store));
        return out;
    }
    out.push_back("ERR SYNTAX");
    return out;
}

int main(void) {
    Store store;
    UndoStack hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> out = dispatch(store, hist, tokens);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
