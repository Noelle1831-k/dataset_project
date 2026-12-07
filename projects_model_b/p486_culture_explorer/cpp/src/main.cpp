#include "common.hpp"
using namespace std;
using namespace engine;

static bool handle(const vector<string>& tokens, Registry& registry, Ops& ops,
    vector<string>& lines) {
    string command = canonical_command(tokens);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        return true;
    }
    if (command == "REGISTER") {
        lines.push_back(ops.register_item(args));
    } else if (command == "UPDATE") {
        lines.push_back(ops.update(args));
    } else if (command == "REMOVE") {
        lines.push_back(ops.remove_item(args));
    } else if (command == "ROLLBACK") {
        lines.push_back(ops.rollback(args));
    } else if (command == "FILTER") {
        lines = filter_items(registry, args);
    } else if (command == "LEADERBOARD") {
        lines = leaderboard(registry, args);
    } else if (command == "REPORT") {
        lines.push_back(args.empty() ? report(registry) : "ERR SYNTAX");
    } else if (command == "INSPECT") {
        lines.push_back(inspect(registry, args));
    } else {
        lines.push_back("ERR SYNTAX");
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    Ops ops{registry, journal};
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        vector<string> lines;
        bool stop = handle(tokens, registry, ops, lines);
        for (const string& line : lines) {
            cout << line << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
