#include "common.hpp"
using namespace std;
namespace engine {

static string route(Registry& registry, Journal& journal, const string& command, const Args& args) {
    if (command == "REGISTER") return ops_register(registry, journal, args);
    if (command == "UPDATE") return ops_update(registry, journal, args);
    if (command == "REMOVE") return ops_remove(registry, journal, args);
    if (command == "STITCH") return ops_stitch(registry, journal, args);
    if (command == "INSPECT") return ops_inspect(registry, journal, args);
    if (command == "QUERY") return srch_query(registry, args);
    if (command == "ROLLBACK") {
        if (!lex_only(args, {"steps"}) || !args.has("steps")) return "ERR SYNTAX";
        i64 parsed = 0;
        if (!lex_bounded(args.get("steps"), 1, 256, parsed)) return "ERR ARG";
        string text, error;
        if (jrn_rollback(journal, registry, static_cast<int>(parsed), text, error)) return text;
        return error;
    }
    return "ERR UNKNOWN";
}

int run_cli() {
    Registry registry;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = lex_tokens(raw);
        if (tokens.empty()) continue;
        string command = tokens[0];
        if (command == "EXIT" || command == "QUIT") break;
        Args args;
        bool parsed = (command == "INSPECT" && tokens.size() == 2 && tokens[1] == "history")
            ? true : lex_parse_args(vector<string>(tokens.begin() + 1, tokens.end()), args);
        if (!parsed) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        try {
            cout << route(registry, journal, command, args) << "\n";
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
}

int main() {
    using namespace engine;
    return run_cli();
}
