#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> dispatch(const string& command, const Args& args, Registry& registry, Journal& journal) {
    if (command == "REGISTER") return ops_register(registry, journal, args);
    if (command == "UPDATE") return ops_update(registry, journal, args);
    if (command == "REMOVE") return ops_remove(registry, journal, args);
    if (command == "ROLLBACK") return ops_rollback(registry, journal, args);
    if (command == "FILTER") return srch_filter(registry, args);
    if (command == "LEADERBOARD") return srch_leaderboard(registry, args);
    if (command == "REPORT") return met_report(registry, args);
    return {"ERR CMD"};
}

int main(void) {
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        string command;
        Args args;
        const Status parsed = lex_parse(line, command, args);
        if (parsed != Status::Ok) {
            cout << "ERR " << lex_code(parsed) << "\n";
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            if (!args.entries.empty()) {
                cout << "ERR ARG\n";
                continue;
            }
            break;
        }
        vector<string> lines;
        try {
            lines = dispatch(command, args, registry, journal);
        } catch (...) {
            lines = {"ERR STATE"};
        }
        for (const string& output : lines) cout << output << "\n";
    }
    return 0;
}
