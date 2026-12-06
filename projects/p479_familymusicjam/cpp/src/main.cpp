#include "app.hpp"

using namespace std;
using namespace jam;

namespace jam {

static string upperCommand(const string &text) {
    string out = "";
    for (size_t i = 0; i < text.size(); i++) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            out.push_back((char)(ch - 'a' + 'A'));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

vector<string> dispatch(Store &store, History &hist, const vector<string> &tokens) {
    string cmd = upperCommand(tokens[0]);
    if (cmd == "ADD") {
        return doAdd(store, hist, tokens);
    }
    if (cmd == "SET") {
        return doSet(store, hist, tokens);
    }
    if (cmd == "DEL") {
        return doDel(store, hist, tokens);
    }
    if (cmd == "UNDO") {
        return doUndo(store, hist, tokens);
    }
    if (cmd == "LIST") {
        return doList(store, tokens);
    }
    if (cmd == "MIX") {
        if (tokens.size() != 1) {
            return {string("ERR ") + ERR_SYNTAX};
        }
        vector<Track> rows = filterTracks(store, false, "");
        return doMix(rows);
    }
    if (cmd == "STATS") {
        return doStats(store, tokens);
    }
    return {string("ERR ") + ERR_SYNTAX};
}

vector<string> run(istream &in) {
    Store store;
    History hist;
    vector<string> out;
    string line;
    while (getline(in, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string head = upperCommand(tokens[0]);
        if (head == "QUIT" || head == "EOF") {
            break;
        }
        vector<string> produced = dispatch(store, hist, tokens);
        for (size_t i = 0; i < produced.size(); i++) {
            out.push_back(produced[i]);
        }
    }
    return out;
}

}  // namespace jam

int main() {
    vector<string> out = jam::run(cin);
    for (size_t i = 0; i < out.size(); i++) {
        cout << out[i] << "\n";
    }
    return 0;
}
