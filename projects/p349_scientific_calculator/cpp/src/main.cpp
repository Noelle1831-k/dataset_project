#include "app.hpp"

#include <iostream>
#include <string>

using namespace std;

string handle_command(const string &command, const string &rest, Store &store, History &history) {
    if (command == "SET") {
        string name;
        string expression;
        if (!split_first(rest, name, expression) || expression.empty()) {
            return "ERR BAD_ARGS";
        }
        if (!valid_name(name)) {
            return "ERR BAD_NAME";
        }
        return cmd_set(store, history, name, expression);
    }
    if (command == "DEL") {
        string name;
        string tail;
        if (!split_first(rest, name, tail) || !tail.empty()) {
            return "ERR BAD_ARGS";
        }
        if (!valid_name(name)) {
            return "ERR BAD_NAME";
        }
        return cmd_delete(store, history, name);
    }
    if (command == "GET") {
        string name;
        string tail;
        if (!split_first(rest, name, tail) || !tail.empty()) {
            return "ERR BAD_ARGS";
        }
        if (!valid_name(name)) {
            return "ERR BAD_NAME";
        }
        return cmd_get(store, name);
    }
    if (command == "EVAL") {
        if (rest.empty()) {
            return "ERR BAD_ARGS";
        }
        return cmd_eval(store, rest);
    }
    if (command == "STATS") {
        if (!rest.empty()) {
            return "ERR BAD_ARGS";
        }
        return cmd_stats(store);
    }
    if (command == "TOP") {
        int limit = parse_count(rest);
        if (limit < 0) {
            return "ERR BAD_ARG";
        }
        return cmd_top(store, limit);
    }
    if (command == "UNDO") {
        if (!rest.empty()) {
            return "ERR BAD_ARGS";
        }
        if (!history.undo(store)) {
            return "ERR NO_HISTORY";
        }
        return "UNDO OK";
    }
    return "ERR BAD_CMD";
}

int main(void) {
    Store store;
    History history;
    string raw;
    while (getline(cin, raw)) {
        string command;
        string rest;
        split_command(raw, command, rest);
        if (command.empty()) {
            continue;
        }
        if (command == "QUIT") {
            break;
        }
        cout << handle_command(command, rest, store, history) << '\n';
    }
    return 0;
}
