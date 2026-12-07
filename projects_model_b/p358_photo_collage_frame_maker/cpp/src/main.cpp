#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    Registry registry;
    Journal journal;
    journal.commit(registry);
    OperationEngine operations(registry);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_split(line);
        if (tokens.empty()) continue;
        string command = tokens[0];
        transform(command.begin(), command.end(), command.begin(),
            [](unsigned char c) { return static_cast<char>(toupper(c)); });
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "EXIT" || command == "QUIT") break;
        vector<string> out;
        bool ok = false;
        if (command == "REGISTER") ok = operations.register_photo(args, out);
        else if (command == "PLACE") ok = operations.place(args, out);
        else if (command == "UPDATE") ok = operations.update(args, out);
        else if (command == "REMOVE") ok = operations.remove_photo(args, out);
        else if (command == "FILTER") ok = run_filter(registry, args, out);
        else if (command == "REPORT" && args.empty()) { ok = true; out = build_report(registry); }
        else if (command == "ROLLBACK") {
            i64 steps = 0, remaining = 0;
            if (args.size() == 1 && lex_parse_int(args[0], 1, 100000, steps)
                && journal.rollback(registry, steps, remaining)) {
                ok = true;
                out.push_back("OK ROLLBACK steps=" + to_string(steps) + " remaining=" + to_string(remaining));
            } else {
                out.push_back("ERR ROLLBACK_RANGE");
            }
        } else {
            out.push_back("ERR UNKNOWN_COMMAND");
        }
        for (const string &output : out) cout << output << '\n';
        if (ok && operations.mutated()) {
            journal.commit(registry);
            operations.reset();
        }
    }
    return 0;
}
