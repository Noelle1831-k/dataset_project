#include "common.hpp"
using namespace std;
using namespace engine;

static void printError(const string& code) {
    cout << "ERR " << code << "\n";
}

static bool runQuery(OperationEngine& engine, const string& name,
                     const vector<string>& args);

static string statusCode(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Full: return "FULL";
        case Status::Empty: return "EMPTY";
        default: return "OK";
    }
}

static bool runCommand(OperationEngine& engine, const Decoded& command) {
    const string& name = command.name;
    const vector<string>& args = command.args;
    if (name == "EXIT" || name == "QUIT") return false;
    if (name == "DEFINE") {
        i64 id, width, height, fill;
        if (!parseIntStrict(args[0], id) || !parseIntStrict(args[2], width) ||
            !parseIntStrict(args[3], height) || !parseIntStrict(args[4], fill)) {
            printError("SYNTAX");
        } else {
            Status status = engine.define(id, args[1], width, height, fill);
            if (status != Status::Ok) printError(statusCode(status));
            else cout << "OK DEFINE id=" << id << " area="
                      << areaOf(*engine.repo.find(id)) << "\n";
        }
        return true;
    }
    if (name == "UPDATE") {
        i64 id, value;
        if (!parseIntStrict(args[0], id) || !parseIntStrict(args[2], value)) {
            printError("SYNTAX");
        } else {
            Status status = engine.update(id, args[1], value);
            if (status != Status::Ok) printError(statusCode(status));
            else cout << "OK UPDATE id=" << id << " field=" << args[1]
                      << " value=" << value << " area="
                      << areaOf(*engine.repo.find(id)) << "\n";
        }
        return true;
    }
    if (name == "REMOVE") {
        i64 id;
        if (!parseIntStrict(args[0], id)) printError("SYNTAX");
        else {
            Status status = engine.remove(id);
            if (status == Status::Ok) cout << "OK REMOVE id=" << id << "\n";
            else printError(statusCode(status));
        }
        return true;
    }
    if (name == "ROLLBACK") {
        i64 steps = 1;
        if (!args.empty() && !parseIntStrict(args[0], steps)) {
            printError("SYNTAX");
        } else if (steps < 1 || steps > 8) {
            printError("ARG");
        } else {
            Status status = engine.rollback(static_cast<int>(steps));
            if (status == Status::Ok) cout << "OK ROLLBACK steps=" << steps << "\n";
            else printError(statusCode(status));
        }
        return true;
    }
    if (name == "FILTER" || name == "LEADERBOARD" || name == "REPORT" ||
        name == "INSPECT") {
        return runQuery(engine, name, args);
    }
    printError("UNKNOWN_CMD");
    return true;
}

static bool runQuery(OperationEngine& engine, const string& name,
                     const vector<string>& args) {
    if (name == "REPORT") {
        cout << renderReport(engine.repo) << "\n";
        return true;
    }
    if (name == "FILTER") {
        if (!validateKind(args[0])) {
            printError("ARG");
            return true;
        }
        i64 limit = 512;
        if (args.size() == 2 && !parseIntStrict(args[1], limit)) {
            printError("SYNTAX");
            return true;
        }
        if (limit < 1 || limit > 512) {
            printError("ARG");
            return true;
        }
        FilterResult found = filterByKind(engine.repo, args[0], static_cast<int>(limit));
        cout << "COUNT " << found.total << "\n";
        for (const string& line : found.lines) cout << line << "\n";
        return true;
    }
    if (name == "LEADERBOARD") {
        i64 count;
        if (!parseIntStrict(args[0], count)) {
            printError("SYNTAX");
            return true;
        }
        if (count < 1 || count > 512) {
            printError("ARG");
            return true;
        }
        LeaderboardResult ranked = selectLeaderboard(engine.repo, static_cast<int>(count));
        cout << "TOP " << ranked.selected << "\n";
        for (const string& line : ranked.lines) cout << line << "\n";
        return true;
    }
    i64 id;
    if (!parseIntStrict(args[0], id)) printError("SYNTAX");
    else {
        const Shape* shape = engine.repo.find(id);
        if (shape == nullptr) printError("NOT_FOUND");
        else cout << shapeLine(*shape) << "\n";
    }
    return true;
}

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        Decoded command = decodeLine(line);
        if (!command.ok) {
            printError("SYNTAX");
            continue;
        }
        if (command.name.empty()) continue;
        if (!runCommand(engine, command)) break;
    }
    return 0;
}
