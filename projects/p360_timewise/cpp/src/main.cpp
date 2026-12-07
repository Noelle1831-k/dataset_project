#include "app.hpp"

using namespace std;

static string upper_command(const string &token) {
    string upper = "";
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch >= 'a' && ch <= 'z') {
            upper += static_cast<char>(ch - 'a' + 'A');
        } else {
            upper += ch;
        }
    }
    return upper;
}

static bool dispatch(Store &db, History &hist, const vector<string> &tokens, vector<string> &out) {
    string command = upper_command(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT") {
        return false;
    }
    if (command == "ADD") {
        out.push_back(add_task(db, hist, args));
        return true;
    }
    if (command == "UPDATE") {
        out.push_back(update_task(db, hist, args));
        return true;
    }
    if (command == "DEL") {
        out.push_back(delete_task(db, hist, args));
        return true;
    }
    if (command == "DONE") {
        out.push_back(complete_task(db, hist, args));
        return true;
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR ARG");
        } else {
            out.push_back(undo(db, hist));
        }
        return true;
    }
    if (command == "PLAN") {
        out = handle_plan(db, args);
        return true;
    }
    if (command == "RANK") {
        out = handle_rank(db, args);
        return true;
    }
    if (command == "QUERY") {
        out = handle_query(db, args);
        return true;
    }
    if (command == "STATS") {
        if (!args.empty()) {
            out.push_back("ERR ARG");
        } else {
            out = handle_stats(db);
        }
        return true;
    }
    out.push_back("ERR CMD");
    return true;
}

int main(void) {
    Store db;
    History hist;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        vector<string> lines;
        bool keep_going = dispatch(db, hist, tokens, lines);
        for (size_t index = 0; index < lines.size(); index += 1) {
            cout << lines[index] << "\n";
        }
        if (!keep_going) {
            break;
        }
    }
    return 0;
}
