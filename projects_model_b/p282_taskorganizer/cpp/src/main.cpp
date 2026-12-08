#include "common.hpp"
using namespace std;
using namespace engine;

static bool dispatch(Engine &engine, const Line &line, vector<string> &lines) {
    if (line.command == "REGISTER") {
        lines.push_back(engine.register_task(line.args));
    } else if (line.command == "UPDATE") {
        lines.push_back(engine.update_task(line.args));
    } else if (line.command == "REMOVE") {
        lines.push_back(engine.remove_task(line.args));
    } else if (line.command == "ROLLBACK") {
        lex_ensure(line.args, {"steps"}, {"steps"});
        lines.push_back(engine.rollback(lex_int(line.args.at("steps"), 1, 100)));
    } else if (line.command == "FILTER") {
        lines = srch_filter(engine.registry, line.args);
    } else if (line.command == "LEADERBOARD") {
        lines = srch_leaderboard(engine.registry, line.args);
    } else if (line.command == "REPORT") {
        lex_ensure(line.args, {});
        lines.push_back(met_report(engine.registry));
    } else if (line.command == "EXIT" || line.command == "QUIT") {
        lex_ensure(line.args, {});
        return true;
    } else {
        throw CliError("SYNTAX");
    }
    return false;
}

int main() {
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        if (raw.find_first_not_of(" \t\r\n") == string::npos) continue;
        bool stop = false;
        vector<string> lines;
        try {
            Line line = lex_line(raw);
            stop = dispatch(engine, line, lines);
        } catch (const CliError &error) {
            lines.assign(1, "ERR " + error.code);
        } catch (const exception &) {
            lines.assign(1, "ERR SYNTAX");
        }
        for (const string &line : lines) cout << line << '\n';
        if (stop) break;
    }
    return 0;
}
