#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string upper(string text) {
    for (char &ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return text;
}

vector<string> dispatch(const string &line, OperationEngine &engine, Registry &registry) {
    const vector<string> tokens = lex_line(line);
    if (tokens.empty()) return {};
    const string command = upper(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "TRACK") return ops_track(engine, args);
    if (command == "UPDATE") return ops_update(engine, args);
    if (command == "REMOVE") return ops_remove(engine, args);
    if (command == "ROLLBACK") return ops_rollback(engine, args);
    if (command == "FILTER") return run_filter(reg_values(registry), args);
    if (command == "LEADERBOARD") return leaderboard(reg_values(registry), args);
    if (command == "REPORT") {
        if (!args.empty()) return {"ERR ARG"};
        return run_report(reg_values(registry));
    }
    return {"ERR SYNTAX"};
}
}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    reg_init(registry);
    jrn_init(journal);
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        const string trimmed = line;
        if (lex_line(trimmed).empty()) continue;
        const vector<string> tokens = lex_line(trimmed);
        const string command = upper(tokens[0]);
        if (command == "EXIT" || command == "QUIT") break;
        const vector<string> output = dispatch(trimmed, engine, registry);
        for (const string &row : output) cout << row << '\n';
    }
    return 0;
}
