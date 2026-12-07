#include "common.hpp"
#include <iostream>
using namespace std;
using namespace engine;

static vector<string> dispatch(OperationEngine& engine, Registry& registry, const Command& command) {
    switch (command.kind) {
    case Cmd::Create: return engine.create(command.args);
    case Cmd::Brush: return engine.brush(command.args);
    case Cmd::Noise: return engine.noise(command.args);
    case Cmd::Blend: return engine.blend(command.args);
    case Cmd::Rollback: return engine.rollback(command.args);
    case Cmd::Report: {
        string ident = decodeId(command.args[0]);
        Texture* texture = registry.get(ident);
        return reportLines(*texture, engine.journal->depth(*texture));
    }
    case Cmd::Leaderboard:
        return leaderboardLines(registry.all(), parseMetric(command.args[0]),
            static_cast<int>(toInt(command.args[1], 1, 20)));
    default: return {};
    }
}

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(&registry, &journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            Command command = tokenize(line);
            if (command.kind == Cmd::Exit || command.kind == Cmd::Quit) {
                cout << "BYE\n";
                break;
            }
            vector<string> lines = dispatch(engine, registry, command);
            for (const string& item : lines) cout << item << "\n";
        } catch (const ProtocolError& error) {
            cout << "ERR " << statusName(error.code) << "\n";
        } catch (const exception&) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
