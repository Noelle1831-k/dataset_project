#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {
void runTaskCommand(const vector<string> &tokens, Store &store,
                    History &history) {
    if (tokens.size() < 2) {
        cout << "ERR SYNTAX\n";
        return;
    }
    const string &action = tokens[1];
    string result;
    if (action == "ADD") {
        AddValues values;
        vector<string> args(tokens.begin() + 2, tokens.end());
        if (!parseAdd(args, values)) {
            cout << "ERR ARG\n";
            return;
        }
        result = addTask(store, history, values);
    } else if (action == "UPDATE") {
        UpdateValues values;
        vector<string> args(tokens.begin() + 2, tokens.end());
        if (!parseUpdate(args, values)) {
            cout << "ERR ARG\n";
            return;
        }
        result = updateTask(store, history, values);
    } else if (action == "DEL") {
        if (tokens.size() != 3) {
            cout << "ERR SYNTAX\n";
            return;
        }
        long long ident = 0;
        if (!parseLong(tokens[2], 1, 1000000000LL, ident)) {
            cout << "ERR ARG\n";
            return;
        }
        result = deleteTask(store, history, ident);
    } else {
        cout << "ERR SYNTAX\n";
        return;
    }
    cout << result << "\n";
}
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        if (!tokenizeLine(line, tokens)) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (tokens[0] == "TASK") {
            runTaskCommand(tokens, store, history);
        } else if (tokens[0] == "UNDO") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            cout << rollback(store, history) << "\n";
        } else if (tokens[0] == "QUERY") {
            if (tokens.size() != 3 && tokens.size() != 4) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            long long begin = 0;
            long long end = 0;
            vector<string> window(tokens.begin() + 1, tokens.begin() + 3);
            bool valid = parseWindow(window, begin, end);
            long long minimum = 0;
            if (tokens.size() == 4) {
                valid = valid && parseLong(tokens[3], 1, 5, minimum);
            }
            if (!valid) {
                cout << "ERR ARG\n";
                continue;
            }
            bool hasMinimum = tokens.size() == 4;
            int priority = static_cast<int>(minimum);
            for (const string &row : queryTasks(store, begin, end,
                                                priority, hasMinimum)) {
                cout << row << "\n";
            }
        } else if (tokens[0] == "RANK") {
            if (tokens.size() != 2) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            long long limit = 0;
            if (!parseLong(tokens[1], 0, 1000000000LL, limit)) {
                cout << "ERR ARG\n";
                continue;
            }
            for (const string &row : rankTasks(store, limit)) {
                cout << row << "\n";
            }
        } else if (tokens[0] == "REPORT") {
            if (tokens.size() != 3) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            long long begin = 0;
            long long end = 0;
            vector<string> window(tokens.begin() + 1, tokens.end());
            if (!parseWindow(window, begin, end)) {
                cout << "ERR ARG\n";
                continue;
            }
            cout << buildReport(store, begin, end) << "\n";
        } else {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
