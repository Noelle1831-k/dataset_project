#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
Result dispatch(Registry& registry, Journal& journal, i64& turns, const Command& command) {
    if (command.verb == "REGISTER") return opsRegister(registry, journal, turns, command);
    if (command.verb == "BUILD") return opsBuild(registry, journal, turns, command);
    if (command.verb == "ACT") return opsAct(registry, journal, turns, command);
    if (command.verb == "STEP") return opsStep(registry, journal, turns, command);
    if (command.verb == "DIPLOMACY") return opsDiplomacy(registry, journal, turns, command);
    if (command.verb == "ROLLBACK") return opsRollback(registry, journal, turns, command);
    if (command.verb == "QUERY") {
        auto found = command.params.find("mode");
        if (found == command.params.end()) return errResult(Status::BadArg);
        const string& mode = found->second;
        if (mode == "state") {
            Status status = lexCheckKeys(command, {"mode"});
            if (status != Status::Ok) return errResult(status);
            return okResult({metState(registry, turns)});
        }
        if (mode == "report") return srchReport(registry, command);
        if (mode == "filter") return srchFilter(registry, command);
        if (mode == "leaderboard") return srchLeaderboard(registry, command);
        if (mode == "metrics") {
            Status status = lexCheckKeys(command, {"mode"});
            if (status != Status::Ok) return errResult(status);
            return okResult({metRollup(registry)});
        }
        return errResult(Status::BadArg);
    }
    return errResult(Status::Syntax);
}
} // namespace

int main() {
    Registry registry;
    Journal journal;
    i64 turns = 0;
    string line;
    while (getline(cin, line)) {
        Command command;
        Status status = lexTokenize(line, command);
        if (status == Status::Empty) continue;
        if (status != Status::Ok) {
            cout << "ERR " << statusError(status) << "\n";
            continue;
        }
        if (command.verb == "EXIT" || command.verb == "QUIT") {
            if (!command.params.empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        Result result = dispatch(registry, journal, turns, command);
        if (result.status == Status::Ok) {
            for (const string& output : result.lines) cout << output << "\n";
        } else {
            cout << "ERR " << statusError(result.status) << "\n";
        }
    }
    return 0;
}
