#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::dispatch(OperationEngine& engine, const string& command,
                                const Fields& fields) {
    if (command == "ROSTER") {
        return srch_run_roster(engine.registry.units, fields);
    }
    if (command == "STATS") {
        lex_require_keys(fields, {});
        return met_render_stats(engine.registry.units, engine.battle);
    }
    return ops_run(engine, command, fields);
}

int engine::run_cli() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = lex_upper(tokens[0]);
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        try {
            Fields fields = lex_split_fields(tokens, 1);
            vector<string> output = dispatch(engine, command, fields);
            for (const string& result : output) {
                cout << result << '\n';
            }
        } catch (const ProtocolError& error) {
            cout << "ERR " << status_tag(error.status) << '\n';
        }
    }
    return 0;
}

int main() {
    return engine::run_cli();
}
