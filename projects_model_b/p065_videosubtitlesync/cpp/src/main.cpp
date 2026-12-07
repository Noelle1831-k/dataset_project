#include "common.hpp"
using namespace std;
using namespace engine;

static bool blank_line(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

static CommandResult dispatch(const string &command, const vector<Pair> &pairs,
                              OperationEngine &engine, Registry &registry,
                              JournalLog &journal) {
    if (command == "REGISTER" || command == "UPDATE"
        || command == "REMOVE" || command == "ROLLBACK") {
        return engine.execute(command, pairs);
    }
    if (command == "FILTER") return filter_tracks(registry, pairs);
    if (command == "LEADERBOARD") return leaderboard(registry, pairs);
    if (command == "REPORT") {
        if (!pairs.empty()) return make_error("EXTRA_ARG");
        return make_ok(report_lines(registry, journal));
    }
    return make_error("UNKNOWN_CMD");
}

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (blank_line(line)) continue;
        ParseResult parsed = tokenize_line(line);
        if (!parsed.ok) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (!parsed.pairs.empty()) cout << "ERR EXTRA_ARG\n";
            else break;
            continue;
        }
        CommandResult result = dispatch(parsed.command, parsed.pairs, engine, registry, journal);
        if (!result.ok) {
            cout << "ERR " << result.error << '\n';
            continue;
        }
        for (const string &output : result.lines) cout << output << '\n';
    }
    return 0;
}
