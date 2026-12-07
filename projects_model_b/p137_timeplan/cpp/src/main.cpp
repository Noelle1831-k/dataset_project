#include "common.hpp"
using namespace std;
using namespace engine;

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

static Outcome handle(OperationEngine &engine, const Registry &registry, const vector<string> &parts) {
    string command = parts[0];
    for (char &ch : command) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
    }
    if (command == "EXIT" || command == "QUIT") {
        return Outcome{{}, true};
    }
    const vector<string> known = {"REGISTER", "UPDATE", "PLAN", "LOG", "REMOVE",
                                  "FILTER", "ROLLBACK", "REPORT"};
    if (find(known.begin(), known.end(), command) == known.end()) {
        return Outcome{{ERR_CMD}, false};
    }
    if (command == "REPORT") {
        if (parts.size() != 1) {
            return Outcome{{ERR_SYNTAX}, false};
        }
        return Outcome{render(analyze(registry)), false};
    }
    FieldMap fields;
    if (!parse_fields(vector<string>(parts.begin() + 1, parts.end()), fields)) {
        return Outcome{{ERR_SYNTAX}, false};
    }
    if (command == "REGISTER") {
        return Outcome{engine.handle_register(fields), false};
    }
    if (command == "UPDATE") {
        return Outcome{engine.handle_update(fields), false};
    }
    if (command == "PLAN") {
        return Outcome{engine.handle_plan(fields), false};
    }
    if (command == "LOG") {
        return Outcome{engine.handle_log(fields), false};
    }
    if (command == "REMOVE") {
        return Outcome{engine.handle_remove(fields), false};
    }
    if (command == "FILTER") {
        return Outcome{engine.handle_filter(fields), false};
    }
    return Outcome{engine.handle_rollback(fields), false};
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> parts = split_line(line);
        if (parts.empty()) {
            continue;
        }
        Outcome outcome = handle(engine, registry, parts);
        for (const string &output : outcome.lines) {
            cout << output << '\n';
        }
        if (outcome.stop) {
            break;
        }
    }
    return 0;
}
