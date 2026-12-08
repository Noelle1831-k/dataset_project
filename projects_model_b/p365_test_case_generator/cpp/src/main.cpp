#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> dispatch(OperationEngine &engine, const string &command, const Fields &fields) {
    if (command == "DEFINE") return engine.define(fields);
    if (command == "UPDATE") return engine.update(fields);
    if (command == "REMOVE") return engine.remove(fields);
    if (command == "ROLLBACK") return engine.rollback(fields);
    if (command == "FILTER") return srch_filter(engine.reg, fields);
    if (command == "RANK") return srch_rank(engine.reg, fields);
    if (command == "REPORT") {
        lex_require_exact(fields, {});
        return met_report(engine.reg);
    }
    throw Error{"UNKNOWN"};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        try {
            Parsed parsed;
            if (!lex_parse(line, parsed)) continue;
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                lex_require_exact(parsed.fields, {});
                break;
            }
            vector<string> lines = dispatch(engine, parsed.command, parsed.fields);
            for (const string &text : lines) cout << text << '\n';
        } catch (const Error &error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
