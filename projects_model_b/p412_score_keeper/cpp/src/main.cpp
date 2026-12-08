#include "common.hpp"

using namespace std;
using namespace engine;

RouteResult engine::route_command(const string &command, const Args &args, OperationEngine &engine) {
    RouteResult result;
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            result.lines.push_back("ERR SYNTAX");
            return result;
        }
        result.stop = true;
        return result;
    }
    if (command == "REGISTER") {
        result.lines = engine.handle_register(args);
        return result;
    }
    if (command == "UPDATE") {
        result.lines = engine.handle_update(args);
        return result;
    }
    if (command == "ROLLBACK") {
        result.lines = engine.handle_rollback(args);
        return result;
    }
    if (command == "FILTER") {
        result.lines = run_filter(engine.registry(), args);
        return result;
    }
    if (command == "LEADERBOARD") {
        result.lines = run_leaderboard(engine.registry(), args);
        return result;
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            result.lines.push_back("ERR ARG");
            return result;
        }
        const vector<const Team *> teams = engine.registry().all_teams();
        const Metrics metrics = compute_metrics(teams, engine.journal().history());
        result.lines.push_back(render_report(metrics));
        return result;
    }
    result.lines.push_back("ERR SYNTAX");
    return result;
}

vector<string> engine::run_stream(istream &input) {
    Registry registry;
    Journal journal;
    OperationEngine operation(registry, journal);
    vector<string> output;
    string line;
    while (getline(input, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        const LexResult token = lex_line(line);
        if (!token.error.empty()) {
            output.push_back("ERR " + token.error);
            continue;
        }
        const RouteResult result = route_command(token.command, token.args, operation);
        output.insert(output.end(), result.lines.begin(), result.lines.end());
        if (result.stop) {
            break;
        }
    }
    return output;
}

int engine::run_cli() {
    const vector<string> output = run_stream(cin);
    for (const string &line : output) {
        cout << line << '\n';
    }
    return 0;
}

int main(void) {
    return engine::run_cli();
}
