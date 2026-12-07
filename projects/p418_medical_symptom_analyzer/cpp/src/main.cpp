#include "app.hpp"

using namespace std;

vector<string> dispatch(Store &store, History &history, const string &command,
                        const vector<string> &args) {
    if (command == "ADD_COND") {
        return add_condition(store, history, args);
    }
    if (command == "UPDATE_COND") {
        return update_condition(store, history, args);
    }
    if (command == "DEL_COND") {
        return delete_condition(store, history, args);
    }
    if (command == "ANALYZE") {
        return analyze(store, history, args);
    }
    if (command == "LIST") {
        return list_conditions(store, args);
    }
    if (command == "STATS") {
        if (args.empty()) {
            return {global_stats(store)};
        }
        if (args.size() == 1) {
            return {patient_stats(store, parse_case_id(args[0]))};
        }
        throw ParseError("SYNTAX");
    }
    if (command == "HISTORY") {
        int limit = 10;
        if (args.size() == 1) {
            limit = parse_int(args[0], 0, 100);
        } else if (!args.empty()) {
            throw ParseError("SYNTAX");
        }
        vector<Action> actions = history.recent(limit);
        vector<string> lines;
        for (size_t index = 0; index < actions.size(); index += 1) {
            lines.push_back("ACT " + to_string(actions[index].seq) + " " +
                            actions[index].kind + " " + actions[index].entity);
        }
        lines.push_back("END " + to_string(actions.size()));
        return lines;
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            throw ParseError("SYNTAX");
        }
        Action action;
        if (!history.undo(store, action)) {
            throw ParseError("NO_HISTORY");
        }
        return {"UNDO " + action.kind + " " + action.entity};
    }
    throw ParseError("UNKNOWN_CMD");
}

static string trim_line(const string &text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && isspace(static_cast<unsigned char>(text[begin]))) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

int main(void) {
    Store store;
    History history;
    string raw;
    while (getline(cin, raw)) {
        string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        string upper = line;
        transform(upper.begin(), upper.end(), upper.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        if (upper == "QUIT") {
            break;
        }
        istringstream stream(line);
        string command;
        vector<string> args;
        stream >> command;
        string token;
        while (stream >> token) {
            args.push_back(token);
        }
        transform(command.begin(), command.end(), command.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        try {
            vector<string> lines = dispatch(store, history, command, args);
            for (size_t index = 0; index < lines.size(); index += 1) {
                cout << lines[index] << "\n";
            }
        } catch (const ParseError &error) {
            cout << "ERR " << error.code << "\n";
        }
    }
    return 0;
}
