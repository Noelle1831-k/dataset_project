// Table-driven command dispatch and the stdin-to-stdout campaign loop.
#include "common.hpp"

namespace engine {
using namespace std;
}  // namespace engine

using namespace std;
using namespace engine;

int main(void) {
    World world;
    Registry registry;
    JournalLog journal;
    OperationEngine operations(world, registry, journal);
    string raw;
    while (getline(cin, raw)) {
        Parsed parsed = lex_parse_line(raw);
        if (!parsed.present) {
            continue;
        }
        if (!parsed.error.empty()) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            cout << "BYE\n";
            break;
        }
        if (parsed.command == "INIT") {
            Outcome result = operations.init(parsed);
            for (const string &line : result.lines) {
                cout << line << '\n';
            }
            continue;
        }
        if (parsed.command == "DEPLOY") {
            Outcome result = operations.deploy(parsed);
            for (const string &line : result.lines) {
                cout << line << '\n';
            }
            continue;
        }
        if (parsed.command == "ORDER") {
            Outcome result = operations.order(parsed);
            for (const string &line : result.lines) {
                cout << line << '\n';
            }
            continue;
        }
        if (parsed.command == "ROLLBACK") {
            Outcome result = journal.rollback(parsed, world, registry);
            for (const string &line : result.lines) {
                cout << line << '\n';
            }
            continue;
        }
        if (parsed.command == "FRONT") {
            if (!world.initialized) {
                cout << "ERR NO_INIT\n";
                continue;
            }
            vector<const Unit *> units;
            string error;
            srch_select(registry, parsed, units, error);
            if (!error.empty()) {
                cout << "ERR " << error << '\n';
                continue;
            }
            for (const string &line : srch_render(units)) {
                cout << line << '\n';
            }
            continue;
        }
        if (parsed.command == "REPORT") {
            if (!world.initialized) {
                cout << "ERR NO_INIT\n";
                continue;
            }
            if (!lex_require_keys(parsed, {}).empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            cout << met_render(world, registry) << '\n';
            continue;
        }
        cout << "ERR SYNTAX\n";
    }
    return 0;
}
