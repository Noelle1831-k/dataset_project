#include "app.hpp"
#include <iostream>
using namespace std;

int main() {
    Store store;
    History history;
    history.limit = 40;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        for (size_t i = 0; i < command.size(); ++i) {
            if (command[i] >= 'a' && command[i] <= 'z') {
                command[i] = command[i] - 32;
            }
        }
        if (command == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        string result;
        bool mutation = command == "NEW" || command == "ADD" || command == "UPD"
            || command == "DEL" || command == "MARK";
        if (mutation) {
            historyPush(history, store);
        }
        if (command == "NEW") {
            result = createBook(store, args);
        } else if (command == "ADD") {
            mutation = true;
            result = createNote(store, args);
        } else if (command == "UPD") {
            mutation = true;
            result = updateNote(store, args);
        } else if (command == "DEL") {
            mutation = true;
            result = deleteNote(store, args);
        } else if (command == "MARK") {
            mutation = true;
            result = toggleMark(store, args);
        } else if (command == "FIND") {
            if (args.size() != 1 || !validKey(args[0])) {
                result = "ERR BAD_ARGS";
            } else {
                result = renderNotes(findNotes(store, args[0]), -1);
            }
        } else if (command == "TOP") {
            long long value = 0;
            if (args.size() != 1 || !parseInteger(args[0], value)) {
                result = "ERR BAD_INT";
            } else if (value < 1) {
                result = "ERR RANGE";
            } else {
                result = renderNotes(topNotes(store, static_cast<int>(value)), -1);
            }
        } else if (command == "STATS") {
            result = args.empty() ? buildStats(store) : "ERR BAD_ARGS";
        } else if (command == "UNDO") {
            result = historyUndo(history, store);
        } else {
            result = "ERR BAD_CMD";
        }
        if (mutation && result.rfind("ERR ", 0) == 0) {
            historyDiscard(history);
        }
        cout << result << "\n";
    }
    return 0;
}
