#include "app.hpp"

#include <iostream>

using namespace std;

void fail(const string &code) {
    cout << "ERR " << code << "\n";
}

void handle_add(Store &store, vector<Record> &stack, const vector<string> &args) {
    if (args.size() != 5) {
        fail("ARGS");
        return;
    }
    int amount = 0;
    int day = 0;
    string kind;
    bool good = valid_id(args[0]) && parse_kind(args[1], kind) &&
        parse_amount(args[2], amount) && parse_day(args[3], day) && valid_category(args[4]);
    if (!good) {
        fail("TYPE");
        return;
    }
    Record record;
    string code = add_entry(store, args[0], kind, amount, day, args[4], record);
    if (code != "OK") {
        fail(code);
        return;
    }
    push_record(stack, record);
    cout << "OK ADD " << args[0] << "\n";
}

void handle_update(Store &store, vector<Record> &stack, const vector<string> &args) {
    if (args.size() != 4) {
        fail("ARGS");
        return;
    }
    int amount = 0;
    int day = 0;
    bool good = valid_id(args[0]) && parse_amount(args[1], amount) &&
        parse_day(args[2], day) && valid_category(args[3]);
    if (!good) {
        fail("TYPE");
        return;
    }
    Record record;
    string code = update_entry(store, args[0], amount, day, args[3], record);
    if (code != "OK") {
        fail(code);
        return;
    }
    push_record(stack, record);
    cout << "OK UPDATE " << args[0] << "\n";
}

void handle_delete(Store &store, vector<Record> &stack, const vector<string> &args) {
    if (args.size() != 1) {
        fail("ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        fail("TYPE");
        return;
    }
    Record record;
    string code = delete_entry(store, args[0], record);
    if (code != "OK") {
        fail(code);
        return;
    }
    push_record(stack, record);
    cout << "OK DELETE " << args[0] << "\n";
}

void handle_list(const Store &store, const vector<string> &args) {
    if (args.size() != 2 && args.size() != 3) {
        fail("ARGS");
        return;
    }
    int low = 0;
    int high = 0;
    string kind;
    bool good = parse_day(args[0], low) && parse_day(args[1], high);
    if (args.size() == 3) {
        good = good && parse_kind(args[2], kind);
    }
    if (!good) {
        fail("TYPE");
        return;
    }
    if (low > high) {
        fail("RANGE");
        return;
    }
    vector<Entry> found = list_schedule(store, low, high, kind);
    for (const Entry &entry : found) {
        cout << "ITEM " << entry.line() << "\n";
    }
    cout << "LISTEND " << found.size() << "\n";
}

void handle_rank(const Store &store, const vector<string> &args) {
    if (args.size() != 3 && args.size() != 4) {
        fail("ARGS");
        return;
    }
    int low = 0;
    int high = 0;
    int limit = 0;
    string kind;
    bool good = parse_day(args[0], low) && parse_day(args[1], high) &&
        parse_uint(args[2], 1, 2000, limit);
    if (args.size() == 4) {
        good = good && parse_kind(args[3], kind);
    }
    if (!good) {
        fail("TYPE");
        return;
    }
    if (low > high) {
        fail("RANGE");
        return;
    }
    vector<Entry> shown;
    int total = 0;
    rank_schedule(store, low, high, limit, kind, shown, total);
    int index = 1;
    for (const Entry &entry : shown) {
        cout << "RANK " << index << " " << entry.line() << "\n";
        index += 1;
    }
    cout << "RANKEND " << shown.size() << " " << total << "\n";
}

void handle_summary(const Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        fail("ARGS");
        return;
    }
    int low = 0;
    int high = 0;
    if (!parse_day(args[0], low) || !parse_day(args[1], high)) {
        fail("TYPE");
        return;
    }
    if (low > high) {
        fail("RANGE");
        return;
    }
    cout << summary_line(store, low, high) << "\n";
}

int main() {
    Store store = make_store();
    vector<Record> stack;
    string line;
    while (getline(cin, line)) {
        string command;
        vector<string> args;
        if (!split_line(line, command, args)) {
            continue;
        }
        if (command == "QUIT") {
            break;
        }
        if (command == "ADD") {
            handle_add(store, stack, args);
        } else if (command == "UPDATE") {
            handle_update(store, stack, args);
        } else if (command == "DELETE") {
            handle_delete(store, stack, args);
        } else if (command == "LIST") {
            handle_list(store, args);
        } else if (command == "RANK") {
            handle_rank(store, args);
        } else if (command == "SUMMARY") {
            handle_summary(store, args);
        } else if (command == "UNDO") {
            if (args.size() != 0) {
                fail("ARGS");
            } else if (history_depth(stack) == 0) {
                cout << "UNDO EMPTY\n";
            } else {
                Record record;
                undo_last(store, stack, record);
                cout << "UNDO OK " << record.op << " " << record.id << "\n";
            }
        } else {
            fail("UNKNOWN");
        }
    }
    return 0;
}
