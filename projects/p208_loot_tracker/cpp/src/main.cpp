#include "app.hpp"

#include <iostream>

using namespace std;

void dispatch(Store &store, History &journal, const string &cmd,
              const vector<string> &args, vector<string> &out, bool &stop) {
    if (cmd == "QUIT") {
        stop = true;
        return;
    }
    if (cmd == "ADD") {
        Reply reply = addItem(store, args);
        if (!reply.err.empty()) {
            out.push_back("ERR " + reply.err);
            return;
        }
        journal.push(reply.entry);
        for (int i = 0; i < (int)reply.lines.size(); i++) {
            out.push_back(reply.lines[i]);
        }
        return;
    }
    if (cmd == "UPDATE") {
        Reply reply = updateItem(store, args);
        if (!reply.err.empty()) {
            out.push_back("ERR " + reply.err);
            return;
        }
        journal.push(reply.entry);
        for (int i = 0; i < (int)reply.lines.size(); i++) {
            out.push_back(reply.lines[i]);
        }
        return;
    }
    if (cmd == "REMOVE") {
        Reply reply = removeItem(store, args);
        if (!reply.err.empty()) {
            out.push_back("ERR " + reply.err);
            return;
        }
        journal.push(reply.entry);
        for (int i = 0; i < (int)reply.lines.size(); i++) {
            out.push_back(reply.lines[i]);
        }
        return;
    }
    if (cmd == "TICK") {
        Reply reply = tickItems(store, args);
        if (!reply.err.empty()) {
            out.push_back("ERR " + reply.err);
            return;
        }
        journal.push(reply.entry);
        for (int i = 0; i < (int)reply.lines.size(); i++) {
            out.push_back(reply.lines[i]);
        }
        return;
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR ARG");
            return;
        }
        string kind;
        string err;
        if (!undoLast(store, journal, kind, err)) {
            out.push_back("ERR " + err);
            return;
        }
        out.push_back("OK UNDO " + kind);
        return;
    }
    if (cmd == "LIST") {
        Reply reply = runList(store, args);
        if (!reply.err.empty()) {
            out.push_back("ERR " + reply.err);
            return;
        }
        for (int i = 0; i < (int)reply.lines.size(); i++) {
            out.push_back(reply.lines[i]);
        }
        return;
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            out.push_back("ERR ARG");
            return;
        }
        vector<string> stats = runStats(store);
        for (int i = 0; i < (int)stats.size(); i++) {
            out.push_back(stats[i]);
        }
        return;
    }
    out.push_back("ERR CMD");
}

vector<string> runStream(const string &text) {
    Store store;
    History journal;
    vector<string> out;
    string line;
    for (int i = 0; i <= (int)text.size(); i++) {
        if (i < (int)text.size() && text[i] != '\n') {
            line.push_back(text[i]);
            continue;
        }
        string cmd;
        vector<string> args;
        parseCommand(line, cmd, args);
        line.clear();
        if (cmd.empty()) {
            continue;
        }
        bool stop = false;
        dispatch(store, journal, cmd, args, out, stop);
        if (stop) {
            break;
        }
    }
    return out;
}

int main(void) {
    string text;
    string line;
    while (getline(cin, line)) {
        text += line;
        text.push_back('\n');
    }
    vector<string> out = runStream(text);
    for (int i = 0; i < (int)out.size(); i++) {
        printf("%s\n", out[i].c_str());
    }
    return 0;
}
