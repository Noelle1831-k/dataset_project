#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct CommandResult {
    vector<string> lines;
    bool stop = false;
};

CommandResult handleCommand(const vector<string> &tokens, OperationEngine &engine) {
    const string &command = tokens[0];
    vector<string> rest(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        if (!rest.empty()) throw ProtocolError("ARGS");
        return CommandResult{{}, true};
    }
    if (command == "REGISTER") {
        PairArgs args = parsePairs(rest, {"id", "name", "focus"});
        return CommandResult{engine.registerMember(args), false};
    }
    if (command == "PRACTICE") {
        PairArgs args = parsePairs(rest, {"id", "skill", "points"});
        return CommandResult{engine.practice(args), false};
    }
    if (command == "GOAL") {
        PairArgs args = parsePairs(rest, {"id", "skill", "target"});
        return CommandResult{engine.goal(args), false};
    }
    if (command == "ROLLBACK") {
        PairArgs args = parsePairs(rest, {}, {"steps"});
        return CommandResult{engine.rollback(args), false};
    }
    if (command == "REPORT") {
        PairArgs args = parsePairs(rest, {"id"});
        return CommandResult{renderReport(engine.registry, validId(args.at("id"))), false};
    }
    if (command == "LEADERBOARD") {
        PairArgs args = parsePairs(rest, {"skill"}, {"limit"});
        bool known = false;
        for (const auto &skill : skills()) known = known || skill == args.at("skill");
        if (!known) throw ProtocolError("VALUE");
        i64 limit = args.has("limit") ? parseInt(args.at("limit")) : 5;
        if (limit < 1 || limit > 50) throw ProtocolError("RANGE");
        return CommandResult{leaderboard(engine.registry, args.at("skill"), limit), false};
    }
    if (command == "MATCH") {
        PairArgs args = parsePairs(rest, {"id"});
        return CommandResult{matchPeer(engine.registry, validId(args.at("id"))), false};
    }
    throw ProtocolError("CMD");
}

}  // namespace

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        try {
            CommandResult result = handleCommand(tokens, engine);
            for (const auto &output : result.lines) cout << output << '\n';
            if (result.stop) break;
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}
