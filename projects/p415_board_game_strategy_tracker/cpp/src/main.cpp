#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> dispatch(Store &st, History &hist,
                        const vector<string> &fields) {
    vector<string> lines;
    string cmd = upperToken(fields[0]);
    if (cmd == "INIT") {
        lines.push_back(doInit(st, fields));
        return lines;
    }
    if (!st.active) {
        lines.push_back(errCode("NO_SESSION"));
        return lines;
    }
    if (cmd == "ADD") {
        lines.push_back(doAdd(st, hist, fields));
        return lines;
    }
    if (cmd == "UPD") {
        lines.push_back(doUpd(st, hist, fields));
        return lines;
    }
    if (cmd == "DEL") {
        lines.push_back(doDel(st, hist, fields));
        return lines;
    }
    if (cmd == "UNDO") {
        lines.push_back(doUndo(st, hist, fields));
        return lines;
    }
    if (cmd == "QUERY") {
        return doQuery(st, fields);
    }
    if (cmd == "TOP") {
        return doTop(st, fields);
    }
    if (cmd == "STATS") {
        if (fields.size() != 1) {
            lines.push_back(errCode("SYNTAX"));
            return lines;
        }
        return doStats(st);
    }
    lines.push_back(errCode("SYNTAX"));
    return lines;
}

int main(void) {
    Store st;
    History hist;
    storeReset(st);
    histReset(hist);
    string line;
    while (getline(cin, line)) {
        vector<string> fields = splitFields(line);
        if (fields.empty()) {
            continue;
        }
        if (upperToken(fields[0]) == "QUIT") {
            break;
        }
        vector<string> out = dispatch(st, hist, fields);
        for (const string &row : out) {
            cout << row << "\n";
        }
    }
    return 0;
}
