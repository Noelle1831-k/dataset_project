#include "app.hpp"
#include <iostream>
using namespace std;

string dispatch(Store &store, History &history, const vector<string> &tokens) {
    string out;
    if (mutate(store, history, tokens, out)) { return out; }
    if (tokens[0] == "LIST") { return listRecords(store, tokens); }
    if (tokens[0] == "TOP") { return topRecords(store, tokens); }
    if (tokens[0] == "PARTY") { return bestParty(store, tokens); }
    if (tokens[0] == "STATS") {
        if (tokens.size() != 1) { return "ERR SYNTAX"; }
        return statsLine(store);
    }
    return "ERR CMD";
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) { continue; }
        if (tokens[0] == "QUIT") { break; }
        cout << dispatch(store, history, tokens) << "\n";
    }
    return 0;
}
