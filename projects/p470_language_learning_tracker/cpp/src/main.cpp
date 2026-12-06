#include "app.hpp"
#include <iostream>
using namespace std;

bool read_number(const string &token, int low, int high, int &value, string &error) {
    int parsed = 0;
    if (!parse_int(token, parsed)) {
        error = "BAD_INT";
        return false;
    }
    if (!in_range(parsed, low, high)) {
        error = "RANGE";
        return false;
    }
    value = parsed;
    return true;
}

int main() {
    State state = new_state();
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> args = split_args(line);
        if (args.empty()) {
            continue;
        }
        string command = args[0];
        if (command == "QUIT") {
            break;
        }
        if (command == "GOAL") {
            if (!require_argc(args, 3)) {
                cout << "ERR BAD_ARGS\n";
                continue;
            }
            int gid = 0, target = 0;
            string first, second;
            bool ok_gid = read_number(args[1], 1, 1000000, gid, first);
            bool ok_target = read_number(args[2], 1, 100000, target, second);
            if (!ok_gid || !ok_target) {
                cout << "ERR " << (ok_gid ? second : first) << "\n";
                continue;
            }
            string failure = set_goal(state, history, gid, target);
            if (!failure.empty()) {
                cout << "ERR " << failure << "\n";
            } else {
                cout << "OK GOAL " << gid << " " << target << "\n";
            }
        } else if (command == "SESSION") {
            if (!require_argc(args, 5)) {
                cout << "ERR BAD_ARGS\n";
                continue;
            }
            int sid = 0, gid = 0, minutes = 0, day = 0;
            string error;
            bool ok = read_number(args[1], 1, 1000000, sid, error);
            if (ok) {
                ok = read_number(args[2], 1, 1000000, gid, error);
            }
            if (ok) {
                ok = read_number(args[3], 1, 1440, minutes, error);
            }
            if (ok) {
                ok = read_number(args[4], 0, 10000, day, error);
            }
            if (!ok) {
                cout << "ERR " << error << "\n";
                continue;
            }
            if (find_goal(state, gid) == nullptr) {
                cout << "ERR NO_GOAL\n";
                continue;
            }
            string failure = create_session(state, history, sid, gid, minutes, day);
            if (!failure.empty()) {
                cout << "ERR " << failure << "\n";
            } else {
                cout << "OK SESSION " << sid << " " << gid << " " << minutes << " " << day << "\n";
            }
        } else if (command == "WORD") {
            if (!require_argc(args, 5) || !valid_term(args[3])) {
                cout << "ERR BAD_ARGS\n";
                continue;
            }
            int wid = 0, gid = 0, mastery = 0;
            string wid_error, mastery_error, gid_error;
            bool ok_wid = read_number(args[1], 1, 1000000, wid, wid_error);
            bool ok_mastery = read_number(args[4], 0, 100, mastery, mastery_error);
            bool ok_gid = read_number(args[2], 1, 1000000, gid, gid_error);
            if (!ok_wid || !ok_mastery || !ok_gid) {
                string chosen = ok_wid ? (ok_mastery ? gid_error : mastery_error) : wid_error;
                cout << "ERR " << chosen << "\n";
                continue;
            }
            if (find_goal(state, gid) == nullptr) {
                cout << "ERR NO_GOAL\n";
                continue;
            }
            string failure = put_word(state, history, wid, gid, args[3], mastery);
            if (!failure.empty()) {
                cout << "ERR " << failure << "\n";
            } else {
                cout << "OK WORD " << wid << " " << gid << " " << args[3] << " " << mastery << "\n";
            }
        } else if (command == "DROP") {
            if (!require_argc(args, 3) || (args[1] != "G" && args[1] != "S" && args[1] != "W")) {
                cout << "ERR BAD_ARGS\n";
                continue;
            }
            int ident = 0;
            string error;
            if (!read_number(args[2], 1, 1000000, ident, error)) {
                cout << "ERR " << error << "\n";
                continue;
            }
            string failure;
            if (args[1] == "G") {
                failure = remove_goal(state, history, ident);
            } else if (args[1] == "S") {
                failure = remove_session(state, history, ident);
            } else {
                failure = remove_word(state, history, ident);
            }
            if (!failure.empty()) {
                cout << "ERR " << failure << "\n";
            } else {
                cout << "OK DROP " << args[1] << " " << ident << "\n";
            }
        } else if (command == "UNDO") {
            if (!require_argc(args, 1)) {
                cout << "ERR BAD_ARGS\n";
                continue;
            }
            string action;
            if (undo(history, state, action)) {
                cout << "OK UNDO " << action << "\n";
            } else {
                cout << "ERR EMPTY_HISTORY\n";
            }
        } else if (command == "QUERY") {
            if (!require_argc(args, 4)) {
                cout << "ERR BAD_ARGS\n";
                continue;
            }
            int gid = 0, low = 0, high = 0;
            string gid_error, low_error, high_error;
            bool ok_gid = read_number(args[1], 1, 1000000, gid, gid_error);
            bool ok_low = read_number(args[2], 0, 10000, low, low_error);
            bool ok_high = read_number(args[3], 0, 10000, high, high_error);
            if (!ok_gid || !ok_low || !ok_high) {
                string chosen = ok_gid ? (ok_low ? high_error : low_error) : gid_error;
                cout << "ERR " << chosen << "\n";
                continue;
            }
            if (low > high) {
                cout << "ERR RANGE\n";
                continue;
            }
            if (find_goal(state, gid) == nullptr) {
                cout << "ERR NO_GOAL\n";
                continue;
            }
            for (const string &output : query_goal(state, gid, low, high)) {
                cout << output << "\n";
            }
        } else if (command == "RANK") {
            if (!require_argc(args, 2)) {
                cout << "ERR BAD_ARGS\n";
                continue;
            }
            int limit = 0;
            string error;
            if (!read_number(args[1], 1, 1000, limit, error)) {
                cout << "ERR " << error << "\n";
                continue;
            }
            vector<string> rows = rank_goals(state, limit);
            if (rows.empty()) {
                cout << "RANK 0\n";
            }
            for (const string &output : rows) {
                cout << output << "\n";
            }
        } else {
            cout << "ERR UNKNOWN\n";
        }
    }
    return 0;
}
