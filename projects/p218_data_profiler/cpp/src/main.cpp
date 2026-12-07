#include "app.hpp"

using namespace std;

static void print_rows(const string &label, const vector<Record> &rows) {
    cout << label << " " << rows.size() << "\n";
    for (size_t i = 0; i < rows.size(); i += 1) {
        string score = rows[i].score < 0 ? "_" : to_string(rows[i].score);
        cout << "ROW " << rows[i].id << " " << rows[i].name << " " << score
             << " " << rows[i].city << "\n";
    }
}

static string handle_query(const Store &store, const vector<string> &args) {
    string field = args[0];
    string op = args[1];
    string target = args[2];
    if (!valid_field(field)) {
        return "ERR FIELD";
    }
    if (field == "score") {
        if (op != "=" && op != "!=" && op != "<" && op != "<=" && op != ">" && op != ">=") {
            return "ERR OP";
        }
        long long value = 0;
        if (target != "_" && !parse_integer(target, value)) {
            return "ERR VALUE";
        }
    } else if (op != "=" && op != "!=" && op != "~") {
        return "ERR OP";
    }
    print_rows("MATCH", run_query(store, field, op, target));
    return "";
}

static void dispatch(Store &store, History &history, const ParsedCommand &parsed) {
    if (parsed.command == "CREATE") {
        cout << create_row(store, history, parsed.args) << "\n";
    } else if (parsed.command == "UPDATE") {
        cout << update_row(store, history, parsed.args) << "\n";
    } else if (parsed.command == "DELETE") {
        cout << delete_row(store, history, parsed.args) << "\n";
    } else if (parsed.command == "UNDO") {
        cout << apply_undo(store, history) << "\n";
    } else if (parsed.command == "QUERY") {
        string message = handle_query(store, parsed.args);
        if (!message.empty()) {
            cout << message << "\n";
        }
    } else if (parsed.command == "RANK") {
        int limit = 0;
        if (!parse_limit(parsed.args[0], limit)) {
            cout << "ERR K\n";
            return;
        }
        print_rows("RANK", rank_rows(store, limit));
    } else if (parsed.command == "PROFILE") {
        vector<string> lines = profile_report(store);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    } else {
        cout << "ERR SYNTAX\n";
    }
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        ParsedCommand parsed = parse_command(tokens);
        if (!parsed.valid) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.command == "QUIT") {
            break;
        }
        dispatch(store, history, parsed);
    }
    return 0;
}
