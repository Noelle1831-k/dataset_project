#include "common.hpp"

using namespace std;
using namespace engine;

static OpResult dispatch(const string &verb, const Args &args, OperationEngine &engine,
                         Registry &registry, JournalLog &journal) {
    if (verb == "CREATE") return engine.create(args);
    if (verb == "EDIT") return engine.edit(args);
    if (verb == "UNDO") return engine.undo(args);
    if (verb == "REMOVE") return engine.remove(args);
    if (verb == "SEARCH") return srch_search(registry.ordered(), args);
    if (verb == "REPORT") return met_report(registry, journal, args);
    if (verb == "LEADERBOARD") return srch_leaderboard(registry.ordered(), args);
    return err_result("SYNTAX");
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        ParsedLine parsed = lex_parse_line(line);
        if (!parsed.ok) {
            cout << "ERR " << parsed.code << '\n';
            continue;
        }
        if (parsed.verb == "EXIT" || parsed.verb == "QUIT") {
            break;
        }
        OpResult result = dispatch(parsed.verb, parsed.args, engine, registry, journal);
        if (result.ok) {
            for (const string &output : result.lines) {
                cout << output << '\n';
            }
        } else {
            cout << "ERR " << result.code << '\n';
        }
    }
    return 0;
}
