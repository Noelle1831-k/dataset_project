#include "common.hpp"

using namespace std;
using namespace engine;

static string join_lines(const vector<string> &lines) {
    string rendered;
    for (size_t index = 0; index < lines.size(); ++index) {
        if (index > 0) rendered += "\n";
        rendered += lines[index];
    }
    return rendered;
}

vector<string> engine::dispatch(OperationEngine &engine, const ParsedLine &line,
                                bool &should_stop) {
    static const vector<string> COMMANDS = {"INIT", "REGISTER", "ACT", "QUERY",
                                            "ROLLBACK", "REPORT", "EXIT", "QUIT"};
    if (find(COMMANDS.begin(), COMMANDS.end(), line.command) == COMMANDS.end()) {
        throw CommandError("UNKNOWN_COMMAND");
    }
    should_stop = false;
    if (line.command == "EXIT" || line.command == "QUIT") {
        if (!line.args.empty() || !line.positionals.empty()) throw CommandError("BAD_ARG");
        should_stop = true;
        return {"BYE"};
    }
    if (line.command == "ACT") return engine.act(line.args, line.positionals);
    if (!line.positionals.empty()) throw CommandError("BAD_ARG");
    if (line.command == "INIT") return engine.init(line.args);
    if (line.command == "REGISTER") return engine.register_sighting(line.args);
    if (line.command == "QUERY") return engine.query(line.args);
    if (line.command == "ROLLBACK") return engine.rollback(line.args);
    return engine.report(line.args);
}

string engine::run_text(const string &source) {
    OperationEngine engine;
    vector<string> output;
    istringstream input(source);
    string raw;
    while (getline(input, raw)) {
        if (!raw.empty() && raw.back() == '\r') raw.pop_back();
        optional<ParsedLine> parsed;
        try {
            parsed = parse_line(raw);
        } catch (const CommandError &error) {
            output.push_back("ERR " + error.code());
            continue;
        }
        if (!parsed) continue;
        try {
            bool should_stop = false;
            vector<string> lines = dispatch(engine, *parsed, should_stop);
            output.insert(output.end(), lines.begin(), lines.end());
            if (should_stop) break;
        } catch (const CommandError &error) {
            output.push_back("ERR " + error.code());
        }
    }
    return join_lines(output);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ostringstream buffer;
    buffer << cin.rdbuf();
    string rendered = engine::run_text(buffer.str());
    if (!rendered.empty()) cout << rendered << '\n';
    return 0;
}
