#include "common.hpp"

using namespace std;
using namespace engine;

static string statusName(Status code) {
    switch (code) {
    case Status::BadArg:
        return "ARG";
    case Status::NotFound:
        return "NOT_FOUND";
    case Status::Duplicate:
        return "DUPLICATE";
    case Status::Empty:
        return "EMPTY";
    case Status::Capacity:
        return "CAPACITY";
    case Status::Syntax:
        return "SYNTAX";
    case Status::Unknown:
        return "UNKNOWN";
    default:
        return "ARG";
    }
}

static void emitError(const string& code) {
    cout << "ERR " << code << '\n';
}

static void emitResult(const OpsResult& result) {
    if (result.ok) {
        cout << result.line << '\n';
    } else {
        emitError(statusName(result.code));
    }
}

static bool handleLeaderboard(const vector<string>& args, Registry& registry) {
    if (args.empty()) {
        emitError("SYNTAX");
        return true;
    }
    i64 limit = 0;
    if (!parseUint(args[0], limit) || limit < 1 || limit > 100) {
        emitError("ARG");
        return true;
    }
    bool has_region = false;
    string region;
    string metric = "score";
    vector<string> seen;
    for (size_t index = 1; index < args.size(); ++index) {
        string key;
        string value;
        if (!parseKV(args[index], key, value) ||
            (key != "region" && key != "metric") ||
            find(seen.begin(), seen.end(), key) != seen.end()) {
            emitError("ARG");
            return true;
        }
        seen.push_back(key);
        if (key == "region") {
            if (!normalizeRegion(value, region)) {
                emitError("ARG");
                return true;
            }
            has_region = true;
        } else if (!parseEnum(value, {"score", "actual", "potential"}, metric)) {
            emitError("ARG");
            return true;
        }
    }
    vector<Territory> pool;
    for (const Territory& territory : registry.allTerritories()) {
        if (territory.status == "active" &&
            (!has_region || territory.region == region)) {
            pool.push_back(territory);
        }
    }
    for (const string& line : leaderboard(pool, static_cast<int>(limit), metric)) {
        cout << line << '\n';
    }
    return true;
}

static bool handleUpdate(const vector<string>& args, OperationEngine& engine) {
    if (args.size() < 2) {
        emitError("SYNTAX");
        return true;
    }
    vector<pair<string, string>> changes;
    vector<string> seen;
    for (size_t index = 1; index < args.size(); ++index) {
        string key;
        string value;
        if (!parseKV(args[index], key, value) ||
            find(seen.begin(), seen.end(), key) != seen.end()) {
            emitError("ARG");
            return true;
        }
        seen.push_back(key);
        changes.emplace_back(key, value);
    }
    emitResult(engine.update(args[0], changes));
    return true;
}

static bool dispatch(const vector<string>& parts, Registry& registry,
                     OperationEngine& engine) {
    string command = upperWord(parts[0]);
    vector<string> args(parts.begin() + 1, parts.end());
    if (command == "EXIT" || command == "QUIT") {
        return true;
    }
    if (command == "REGISTER") {
        if (args.size() != 4) {
            emitError("SYNTAX");
        } else {
            emitResult(engine.registerRepresentative(args[0], args[1], args[2], args[3]));
        }
        return false;
    }
    if (command == "ASSIGN") {
        if (args.size() != 5) {
            emitError("SYNTAX");
        } else {
            emitResult(engine.assign(args[0], args[1], args[2], args[3], args[4]));
        }
        return false;
    }
    if (command == "UPDATE") {
        return !handleUpdate(args, engine);
    }
    if (command == "REMOVE") {
        if (args.size() != 1) {
            emitError("SYNTAX");
        } else {
            emitResult(engine.remove(args[0]));
        }
        return false;
    }
    if (command == "ROLLBACK") {
        if (args.size() != 1) {
            emitError("SYNTAX");
        } else {
            i64 steps = 0;
            if (!parseUint(args[0], steps) || steps > 1000) {
                emitError("ARG");
            } else {
                emitResult(engine.rollback(steps));
            }
        }
        return false;
    }
    if (command == "FILTER") {
        FilterSpec spec;
        if (!parseFilter(args, spec)) {
            emitError("ARG");
        } else {
            vector<Territory> rows = select(registry.allTerritories(), spec);
            for (const string& line : renderFilter(rows)) {
                cout << line << '\n';
            }
        }
        return false;
    }
    if (command == "LEADERBOARD") {
        handleLeaderboard(args, registry);
        return false;
    }
    emitError("UNKNOWN");
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> parts = splitTokens(line);
        if (parts.empty()) {
            continue;
        }
        if (dispatch(parts, registry, engine)) {
            break;
        }
    }
    return 0;
}
