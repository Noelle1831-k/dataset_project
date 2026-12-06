#include <iostream>
#include <string>
#include <vector>

#include "app.hpp"

using namespace std;

static void fail(const string &code) {
    cout << "ERR " << code << "\n";
}

static string upper_word(const string &text) {
    string result = text;
    for (char &ch : result) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return result;
}

static void handle_add(const vector<string> &fields, Store &state, History &journal) {
    if (fields.size() != 6) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    long long date_value = 0;
    long long capacity_value = 0;
    if (!parse_integer(fields[1], event_value) ||
        !parse_integer(fields[3], date_value) ||
        !parse_integer(fields[5], capacity_value)) {
        fail("SYNTAX");
        return;
    }
    if (!valid_word(fields[2]) || !valid_word(fields[4])) {
        fail("ARG");
        return;
    }
    if (!in_range(event_value, 1, 999999) || !in_range(date_value, 1, 99991231)) {
        fail("ARG");
        return;
    }
    if (!in_range(capacity_value, 1, 1000)) {
        fail("ARG");
        return;
    }
    int event_id = static_cast<int>(event_value);
    int date = static_cast<int>(date_value);
    int capacity = static_cast<int>(capacity_value);
    string code = mut_add(state, event_id, fields[2], date, fields[4], capacity);
    if (!code.empty()) {
        fail(code);
        return;
    }
    history_record_add(journal, event_id);
    cout << "OK\n";
}

static void handle_register(const vector<string> &fields, Store &state, History &journal) {
    if (fields.size() != 4) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    long long team_value = 0;
    long long players_value = 0;
    if (!parse_integer(fields[1], event_value) ||
        !parse_integer(fields[2], team_value) ||
        !parse_integer(fields[3], players_value)) {
        fail("SYNTAX");
        return;
    }
    if (!in_range(event_value, 1, 999999) || !in_range(team_value, 1, 999999)) {
        fail("ARG");
        return;
    }
    if (!in_range(players_value, 1, 100)) {
        fail("ARG");
        return;
    }
    int event_id = static_cast<int>(event_value);
    int team_id = static_cast<int>(team_value);
    int players = static_cast<int>(players_value);
    string code = mut_register(state, event_id, team_id, players);
    if (!code.empty()) {
        fail(code);
        return;
    }
    history_record_register(journal, event_id, team_id, players);
    cout << "OK\n";
}

static void handle_assign(const vector<string> &fields, Store &state, History &journal) {
    if (fields.size() != 3) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    if (!parse_integer(fields[1], event_value)) {
        fail("SYNTAX");
        return;
    }
    if (!valid_word(fields[2]) || !in_range(event_value, 1, 999999)) {
        fail("ARG");
        return;
    }
    int event_id = static_cast<int>(event_value);
    string code = mut_assign(state, event_id, fields[2]);
    if (!code.empty()) {
        fail(code);
        return;
    }
    history_record_assign(journal, event_id);
    cout << "OK\n";
}

static void handle_result(const vector<string> &fields, Store &state, History &journal) {
    if (fields.size() != 4) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    long long home_value = 0;
    long long away_value = 0;
    if (!parse_integer(fields[1], event_value) ||
        !parse_integer(fields[2], home_value) ||
        !parse_integer(fields[3], away_value)) {
        fail("SYNTAX");
        return;
    }
    if (!in_range(event_value, 1, 999999)) {
        fail("ARG");
        return;
    }
    if (!in_range(home_value, 0, 1000) || !in_range(away_value, 0, 1000)) {
        fail("ARG");
        return;
    }
    int event_id = static_cast<int>(event_value);
    int home = static_cast<int>(home_value);
    int away = static_cast<int>(away_value);
    string code = mut_result(state, event_id, home, away);
    if (!code.empty()) {
        fail(code);
        return;
    }
    history_record_result(journal, event_id);
    cout << "OK\n";
}

static void handle_remove(const vector<string> &fields, Store &state, History &journal) {
    if (fields.size() != 2) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    if (!parse_integer(fields[1], event_value)) {
        fail("SYNTAX");
        return;
    }
    if (!in_range(event_value, 1, 999999)) {
        fail("ARG");
        return;
    }
    Event snapshot = Event();
    string code = mut_remove(state, static_cast<int>(event_value), snapshot);
    if (!code.empty()) {
        fail(code);
        return;
    }
    history_record_remove(journal, snapshot);
    cout << "OK\n";
}

static void handle_list(const vector<string> &fields, Store &state) {
    if (fields.size() != 2 && fields.size() != 3) {
        fail("SYNTAX");
        return;
    }
    string mode = upper_word(fields[1]);
    string text_argument = "";
    int date_argument = 0;
    if (mode == "ALL") {
        if (fields.size() != 2) {
            fail("SYNTAX");
            return;
        }
    } else if (mode == "SPORT" || mode == "DATE" || mode == "LOC") {
        if (fields.size() != 3) {
            fail("SYNTAX");
            return;
        }
        if (mode == "DATE") {
            long long date_value = 0;
            if (!parse_integer(fields[2], date_value)) {
                fail("SYNTAX");
                return;
            }
            if (!in_range(date_value, 1, 99991231)) {
                fail("ARG");
                return;
            }
            date_argument = static_cast<int>(date_value);
        } else {
            if (!valid_word(fields[2])) {
                fail("ARG");
                return;
            }
            text_argument = fields[2];
        }
    } else {
        fail("ARG");
        return;
    }
    vector<int> indices = query_filter(state, mode, text_argument, date_argument);
    rank_indices(state, indices);
    cout << "LIST count=" << indices.size() << "\n";
    for (int index : indices) {
        query_print_event(state.events[static_cast<size_t>(index)]);
    }
}

static void run_command(const vector<string> &fields, Store &state, History &journal) {
    string command = upper_word(fields[0]);
    if (command == "ADD_EVENT") {
        handle_add(fields, state, journal);
    } else if (command == "REGISTER") {
        handle_register(fields, state, journal);
    } else if (command == "ASSIGN") {
        handle_assign(fields, state, journal);
    } else if (command == "RESULT") {
        handle_result(fields, state, journal);
    } else if (command == "REMOVE") {
        handle_remove(fields, state, journal);
    } else if (command == "LIST") {
        handle_list(fields, state);
    } else if (command == "STATS") {
        if (fields.size() != 1) {
            fail("SYNTAX");
        } else {
            analytics_print_stats(state);
        }
    } else if (command == "UNDO") {
        if (fields.size() != 1) {
            fail("SYNTAX");
        } else if (!history_undo(journal, state)) {
            fail("EMPTY");
        } else {
            cout << "OK\n";
        }
    } else {
        fail("UNKNOWN");
    }
}

int main() {
    Store state;
    History journal;
    bool initialized = false;
    string line;
    while (getline(cin, line)) {
        vector<string> fields = split_line(line);
        if (fields.empty()) {
            continue;
        }
        string command = upper_word(fields[0]);
        if (command == "QUIT") {
            if (fields.size() == 1) {
                break;
            }
            fail("SYNTAX");
            continue;
        }
        if (command == "INIT") {
            if (fields.size() != 1) {
                fail("SYNTAX");
                continue;
            }
            store_reset(state);
            history_clear(journal);
            initialized = true;
            cout << "OK\n";
            continue;
        }
        if (!initialized) {
            fail("INIT");
            continue;
        }
        run_command(fields, state, journal);
    }
    return 0;
}
