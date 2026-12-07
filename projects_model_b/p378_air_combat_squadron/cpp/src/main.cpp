#include "../src/common.hpp"
#include <iostream>
using namespace std;
using namespace engine;

static string statusCode(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Duplicate: return "DUP";
    case Status::Fuel: return "FUEL";
    case Status::Ammo: return "AMMO";
    case Status::Down: return "DOWN";
    case Status::Rollback: return "ROLLBACK";
    case Status::Unknown: return "UNKNOWN";
    default: return "ARG";
    }
}

static Status dispatch(Repository& repo, Journal& journal, OperationEngine& engine,
                       const vector<string>& tokens, vector<string>& lines) {
    string command = tokens[0];
    for (char& ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "DEPLOY") return engine.deploy(args, lines);
    if (command == "ENGAGE") return engine.engage(args, lines);
    if (command == "SUPPLY") return engine.supply(args, lines);
    if (command == "FILTER") {
        Filter filter;
        if (!parseFilter(args, filter)) return Status::BadArg;
        lines = filterLines(repo.ordered(), filter);
        return Status::Ok;
    }
    if (command == "LEADERBOARD") {
        if (args.size() != 1) return Status::Syntax;
        i64 limit = 0;
        if (!parseInteger(args[0], 1, 10, limit)) return Status::BadArg;
        lines = leaderboardLines(repo.ordered(), limit);
        return Status::Ok;
    }
    if (command == "ROLLBACK") {
        if (args.size() != 1) return Status::Syntax;
        i64 steps = 0;
        if (!parseInteger(args[0], 1, 32, steps)) return Status::BadArg;
        if (!journal.rollback(repo, steps)) return Status::Rollback;
        lines.push_back("OK ROLLBACK steps=" + to_string(steps) + " units="
            + to_string(repo.units.size()) + " ops=" + to_string(repo.operations));
        return Status::Ok;
    }
    if (command == "REPORT") {
        if (!args.empty()) return Status::Syntax;
        lines = reportLines(repo);
        return Status::Ok;
    }
    return Status::Unknown;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Repository repo;
    Journal journal;
    OperationEngine engine(repo, journal);
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = splitLine(raw);
        if (tokens.empty()) continue;
        string verb = tokens[0];
        for (char& ch : verb) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (verb == "EXIT" || verb == "QUIT") break;
        vector<string> lines;
        Status status = dispatch(repo, journal, engine, tokens, lines);
        if (status != Status::Ok) {
            cout << "ERR " << statusCode(status) << "\n";
        } else {
            for (const string& line : lines) cout << line << "\n";
        }
    }
    return 0;
}
