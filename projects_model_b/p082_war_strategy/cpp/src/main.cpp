#include "common.hpp"

using namespace std;

namespace engine {

static vector<string> handleReport(
    OperationEngine &engine, const map<string, string> &args) {
    const set<string> allowed = {
        "mode", "owner", "terrain", "min_income", "max_income", "min_troops",
        "max_troops", "sort", "dir", "limit", "k",
    };
    allowOnly(args, allowed);
    const auto modeIt = args.find("mode");
    if (modeIt == args.end()) {
        fail(Status::BadArg, "missing mode");
    }
    if (modeIt->second == "filter") {
        const vector<Territory> rows = filterTerritories(
            engine.registry.allItems(), args);
        return renderFilter(rows);
    }
    if (modeIt->second == "leaderboard") {
        allowOnly(args, {"mode", "k"});
        const vector<OwnerScore> rows = leaderboard(
            engine.registry.ownerTotals(), args);
        return renderLeaderboard(rows);
    }
    if (modeIt->second == "stats") {
        allowOnly(args, {"mode"});
        const vector<Territory> items = engine.registry.allItems();
        return {renderStats(items, engine.registry.ownerTotals().size())};
    }
    fail(Status::BadArg, "mode " + modeIt->second);
}

static vector<string> dispatch(OperationEngine &engine, const string &command,
                               const map<string, string> &args) {
    if (command == "INIT") {
        return {engine.init(args)};
    }
    if (command == "REGISTER") {
        return {engine.registerTerritory(args)};
    }
    if (command == "MOBILIZE") {
        return {engine.mobilize(args)};
    }
    if (command == "MARCH") {
        return {engine.march(args)};
    }
    if (command == "ROLLBACK") {
        return {engine.rollback(args)};
    }
    if (command == "INSPECT") {
        return {renderInspect(engine.inspect(args))};
    }
    if (command == "REPORT") {
        return handleReport(engine, args);
    }
    fail(Status::UnknownCmd, command);
}

int run() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        try {
            const ParsedLine parsed = parseLine(line);
            if (!parsed.present) {
                continue;
            }
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                break;
            }
            for (const string &output : dispatch(engine, parsed.command, parsed.args)) {
                cout << output << '\n';
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << statusCode(error.status) << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run();
}
