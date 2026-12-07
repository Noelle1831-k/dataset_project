#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> inspectCommand(Registry &registry, const Args &args) {
    if (args.fields.empty()) return summaryLines(registry);
    if (hasExactKeys(args, {"id"})) {
        string id = args.fields.at("id");
        if (!validName(id)) return {"ERR ARG"};
        Piece *piece = registry.find(id);
        return piece == nullptr ? vector<string>{"ERR NOT_FOUND"} : vector<string>{pieceLine(*piece)};
    }
    for (const auto &entry : args.fields) {
        if (entry.first != "cat" && entry.first != "state") return {"ERR SYNTAX"};
    }
    string cat;
    string state;
    if (args.has("cat")) {
        cat = args.fields.at("cat");
        if (!validName(cat)) return {"ERR ARG"};
    }
    if (args.has("state")) {
        state = args.fields.at("state");
        if (!stateNameAllowed(state)) return {"ERR ARG"};
    }
    vector<const Piece *> found = filterPieces(registry, cat, state);
    if (found.empty()) return {"NONE"};
    vector<string> lines;
    for (const Piece *piece : found) lines.push_back(pieceLine(*piece));
    return lines;
}
}

int main() {
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        Parsed parsed = lexLine(line);
        if (!parsed.ok) {
            cout << "ERR " << parsed.err << "\n";
            continue;
        }
        if (parsed.cmd == "EXIT" || parsed.cmd == "QUIT") break;
        OpsResult result = handleMutation(registry, journal, parsed.cmd, parsed.args);
        if (result.handled) {
            for (const string &out : result.lines) cout << out << "\n";
        } else if (parsed.cmd == "INSPECT") {
            for (const string &out : inspectCommand(registry, parsed.args)) cout << out << "\n";
        } else if (parsed.cmd == "LEADERBOARD") {
            if (!hasExactKeys(parsed.args, {"n"})) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            bool limitOk = false;
            int limit = parseInt(parsed.args.fields.at("n"), 1, 100, limitOk);
            if (!limitOk) cout << "ERR ARG\n";
            else if (registry.size() == 0) cout << "ERR EMPTY\n";
            else {
                vector<Row> rows = leaderboardRows(registry, limit);
                for (size_t i = 0; i < rows.size(); ++i) cout << rankLine(static_cast<int>(i) + 1, rows[i]) << "\n";
            }
        } else {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
