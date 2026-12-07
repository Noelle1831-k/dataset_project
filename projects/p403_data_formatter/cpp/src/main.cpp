#include "app.hpp"

#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        string command;
        vector<string> args;
        splitLine(line, command, args);
        if (command.empty()) {
            continue;
        }
        if (command == "QUIT") {
            break;
        }
        if (command == "ADD") {
            cout << addRecord(store, history, args) << '\n';
        } else if (command == "UPDATE") {
            cout << updateRecord(store, history, args) << '\n';
        } else if (command == "DELETE") {
            cout << deleteRecord(store, history, args) << '\n';
        } else if (command == "FORMAT") {
            cout << formatData(store, history, args) << '\n';
        } else if (command == "QUERY") {
            vector<string> lines = queryRecords(store, args);
            for (const string &output : lines) {
                cout << output << '\n';
            }
        } else if (command == "TOP") {
            vector<string> lines = rankRecords(store, args);
            for (const string &output : lines) {
                cout << output << '\n';
            }
        } else if (command == "STATS") {
            if (!args.empty()) {
                cout << "ERR ARGS" << '\n';
            } else {
                vector<string> lines = statsReport(store);
                for (const string &output : lines) {
                    cout << output << '\n';
                }
            }
        } else if (command == "UNDO") {
            if (!args.empty()) {
                cout << "ERR ARGS" << '\n';
            } else if (history.canUndo()) {
                history.undo(store);
                cout << "OK UNDO " << store.size() << '\n';
            } else {
                cout << "ERR EMPTY" << '\n';
            }
        } else {
            cout << "ERR CMD" << '\n';
        }
    }
    return 0;
}
