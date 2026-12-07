#include "common.hpp"
using namespace std;
using namespace engine;

static void append_lines(const vector<string>& lines) {
    for (const string& line : lines) cout << line << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            ParsedLine parsed = parse_line(line);
            vector<string> lines;
            bool stop = false;
            if (parsed.cmd == "EXIT" || parsed.cmd == "QUIT") {
                if (!parsed.fields.empty()) throw EngineError{"SYNTAX"};
                stop = true;
            } else if (parsed.cmd == "REGISTER") {
                lines = engine.register_target(parsed.fields);
            } else if (parsed.cmd == "UPDATE") {
                lines = engine.update(parsed.fields);
            } else if (parsed.cmd == "REMOVE") {
                lines = engine.remove_target(parsed.fields);
            } else if (parsed.cmd == "ROLLBACK") {
                lines = engine.rollback(parsed.fields);
            } else if (parsed.cmd == "FILTER") {
                lines = run_filter(engine.registry.all(), parsed.fields);
            } else if (parsed.cmd == "LEADERBOARD") {
                lines = run_leaderboard(engine.registry.all(), parsed.fields);
            } else if (parsed.cmd == "REPORT") {
                if (!parsed.fields.empty()) throw EngineError{"SYNTAX"};
                lines = run_report(engine.registry.all(), static_cast<i64>(engine.journal.depth()));
            }
            append_lines(lines);
            if (stop) break;
        } catch (const EngineError& error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
