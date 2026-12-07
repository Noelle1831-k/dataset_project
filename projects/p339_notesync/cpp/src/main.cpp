#include "app.hpp"
#include <iostream>

using namespace std;

static string upper_text(const string &text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        char ch = result[i];
        if (ch >= 'a' && ch <= 'z') {
            result[i] = static_cast<char>(ch - 32);
        }
    }
    return result;
}

static vector<string> dispatch(Store &st, History &hist, const string &verb,
                               const vector<string> &argv) {
    if (verb == "CREATE") {
        return cmd_create(st, hist, argv);
    }
    if (verb == "EDIT") {
        return cmd_edit(st, hist, argv);
    }
    if (verb == "TAG") {
        return cmd_tag(st, hist, argv);
    }
    if (verb == "DEL") {
        return cmd_del(st, hist, argv);
    }
    if (verb == "SYNC") {
        return cmd_sync(st, argv);
    }
    if (verb == "HIST") {
        return cmd_hist(st, argv);
    }
    if (verb == "RESTORE") {
        return cmd_restore(st, hist, argv);
    }
    if (verb == "UNDO") {
        return cmd_undo(st, hist, argv);
    }
    if (verb == "RANK") {
        return cmd_rank(st, argv);
    }
    if (verb == "STATS") {
        return cmd_stats(st, argv);
    }
    return vector<string>(1, "ERR CMD");
}

int main(void) {
    Store st;
    History hist;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        vector<string> fields = tokenize(line);
        if (fields.empty()) {
            continue;
        }
        string verb = upper_text(fields[0]);
        if (verb == "QUIT") {
            break;
        }
        vector<string> argv(fields.begin() + 1, fields.end());
        vector<string> outs = dispatch(st, hist, verb, argv);
        for (size_t i = 0; i < outs.size(); i += 1) {
            cout << outs[i] << "\n";
        }
    }
    return 0;
}
