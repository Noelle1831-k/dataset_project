#include "common.hpp"
#include <cctype>
#include <iostream>
using namespace std;
using namespace engine;

struct RouteResult {
    vector<string> lines;
    bool stop = false;
};

RouteResult route(const vector<string> &tokens, OperationEngine &engine, Registry &registry) {
    string command = tokens[0];
    for (char &character : command) character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) return {{"ERR ARGS"}, false};
        return {{}, true};
    }
    if (command == "CREATE") return {engine.create(args), false};
    if (command == "UPDATE") return {engine.update(args), false};
    if (command == "REMOVE") return {engine.remove(args), false};
    if (command == "ROLLBACK") return {engine.rollback(args), false};
    if (command == "FILTER") {
        if (args.size() != 2) return {{"ERR ARGS"}, false};
        string status = args[0];
        for (char &character : status) character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
        if (status != "ANY" && !domValidStatus(status)) return {{"ERR STATUS"}, false};
        i64 minimum = 0;
        string error;
        if (!lexBounded(args[1], 1, 5, minimum, error)) return {{"ERR " + error}, false};
        vector<Task> rows = srchFilter(registry.allTasks(), status, minimum);
        vector<string> lines;
        for (const Task &task : rows) lines.push_back(domRenderTask(task));
        lines.push_back(metCountLine(static_cast<i64>(rows.size())));
        return {lines, false};
    }
    if (command == "DASHBOARD") {
        if (args.size() != 1) return {{"ERR ARGS"}, false};
        if (!lexIdentifier(args[0])) return {{"ERR NAME"}, false};
        Summary summary = metDashboard(registry.allTasks(), args[0]);
        return {{metDashboardLine(summary)}, false};
    }
    if (command == "LEADERBOARD") {
        if (args.size() != 1) return {{"ERR ARGS"}, false};
        i64 limit = 0;
        string error;
        if (!lexBounded(args[0], 1, 10, limit, error)) return {{"ERR " + error}, false};
        vector<RankRow> rows = srchLeaderboard(registry.allTasks(), limit);
        vector<string> lines;
        for (size_t index = 0; index < rows.size(); ++index) {
            lines.push_back(metRankLine(static_cast<i64>(index + 1), rows[index]));
        }
        lines.push_back(metCountLine(static_cast<i64>(rows.size())));
        return {lines, false};
    }
    return {{"ERR CMD"}, false};
}

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lexTokenize(line);
        if (tokens.empty()) continue;
        RouteResult result = route(tokens, engine, registry);
        for (const string &output : result.lines) cout << output << '\n';
        if (result.stop) break;
    }
    return 0;
}
