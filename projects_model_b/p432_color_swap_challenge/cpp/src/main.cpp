#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

void emitError(const string& code) {
    cout << "ERR " << code << "\n";
}

bool handleCommand(const ParsedLine& parsed, Registry& registry, OperationEngine& engine) {
    const string& command = parsed.command;
    const vector<i64>& args = parsed.args;
    if (command == "QUIT" || command == "EXIT") {
        return true;
    }
    if (command == "INIT") {
        const StartResult result = engine.start(args);
        if (!result.ok) {
            emitError(result.error);
        } else {
            cout << renderInit(result.info) << "\n";
        }
        return false;
    }
    if (command == "SWAP") {
        const SwapResult result = engine.swap(args[0], args[1], args[2], args[3]);
        if (!result.ok) {
            emitError(result.error);
        } else {
            cout << renderSwap(result.info) << "\n";
        }
        return false;
    }
    if (command == "UNDO") {
        const UndoResult result = engine.undo();
        if (!result.ok) {
            emitError(result.error);
        } else {
            cout << renderUndo(result.info) << "\n";
        }
        return false;
    }
    if (command == "FILTER") {
        const FilterResult result = engine.filterColor(args[0]);
        if (!result.ok) {
            emitError(result.error);
        } else {
            for (const string& line : renderFilter(result.color, filterPositions(registry.board, result.color))) {
                cout << line << "\n";
            }
        }
        return false;
    }
    if (command == "BOARD") {
        if (!registry.hasGame()) {
            emitError("NO_GAME");
        } else {
            for (const string& line : renderBoard(registry)) {
                cout << line << "\n";
            }
        }
        return false;
    }
    if (command == "STATS") {
        if (!registry.hasGame()) {
            emitError("NO_GAME");
        } else {
            cout << renderStats(registry, leaderboard(registry.board, 3)) << "\n";
        }
        return false;
    }
    emitError("UNKNOWN_CMD");
    return false;
}

} // namespace

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (std::getline(cin, raw)) {
        const ParsedLine parsed = parseLine(raw);
        if (parsed.blank) {
            continue;
        }
        if (!parsed.error.empty()) {
            emitError(parsed.error);
            continue;
        }
        const int expected = commandArity(parsed.command);
        if (expected >= 0 && parsed.args.size() != static_cast<size_t>(expected)) {
            emitError("SYNTAX");
            continue;
        }
        if (handleCommand(parsed, registry, engine)) {
            break;
        }
    }
    return 0;
}
