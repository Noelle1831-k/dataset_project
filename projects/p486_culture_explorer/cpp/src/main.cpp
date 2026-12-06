#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> dispatch(Store &st, History &hist, const vector<string> &argv) {
    const string &cmd = argv[0];
    vector<string> rest(argv.begin() + 1, argv.end());
    if (cmd == "ADD") {
        return cmdAdd(st, hist, rest);
    }
    if (cmd == "UPDATE") {
        return cmdUpdate(st, hist, rest);
    }
    if (cmd == "DEL") {
        return cmdDelete(st, hist, rest);
    }
    if (cmd == "UNDO") {
        if (!rest.empty()) {
            return {"ERR ARGC"};
        }
        return hist.undo(st);
    }
    if (cmd == "LIST") {
        if (rest.size() != 2) {
            return {"ERR ARGC"};
        }
        if (!isStar(rest[0]) && !isMedium(rest[0])) {
            return {"ERR MEDIUM"};
        }
        if (!isStar(rest[1]) && !isWord(rest[1], 32)) {
            return {"ERR CULTURE"};
        }
        return renderList(filterItems(st, rest[0], rest[1]));
    }
    if (cmd == "RANK") {
        if (rest.size() != 2) {
            return {"ERR ARGC"};
        }
        if (!isStar(rest[0]) && !isMedium(rest[0])) {
            return {"ERR MEDIUM"};
        }
        int k = 0;
        if (!parseInteger(rest[1], k) || k < 1 || k > 1000) {
            return {"ERR K"};
        }
        return renderRank(topK(st, rest[0], k));
    }
    if (cmd == "STATS") {
        if (!rest.empty()) {
            return {"ERR ARGC"};
        }
        return summarize(st);
    }
    return {"ERR CMD"};
}

int main() {
    Store st;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> argv = tokenize(line);
        if (argv.empty()) {
            continue;
        }
        if (argv[0] == "QUIT" || argv[0] == "EOF") {
            if (argv.size() > 1) {
                cout << "ERR ARGC\n";
                continue;
            }
            break;
        }
        vector<string> lines = dispatch(st, hist, argv);
        for (const string &text : lines) {
            cout << text << "\n";
        }
    }
    return 0;
}
