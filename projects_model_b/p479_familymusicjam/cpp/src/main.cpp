#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Outcome failWith(Status status) {
    Outcome outcome;
    outcome.status = status;
    return outcome;
}

Outcome handleFilter(const Args &args, const Registry &registry) {
    string instrument;
    if (!validInstrument(args.get("instrument"), instrument)) {
        return failWith(Status::BadArg);
    }
    bool hasMinLevel = false;
    i64 minLevel = 0;
    if (args.has("minlevel")) {
        if (!toInt(args.get("minlevel"), kLevelMin, kLevelMax, minLevel)) {
            return failWith(Status::BadArg);
        }
        hasMinLevel = true;
    }
    bool hasMaxTempo = false;
    i64 maxTempo = 0;
    if (args.has("maxtempo")) {
        if (!toInt(args.get("maxtempo"), kTempoMin, kTempoMax, maxTempo)) {
            return failWith(Status::BadArg);
        }
        hasMaxTempo = true;
    }
    string mode = "score";
    if (args.has("sort")) {
        mode = toLower(args.get("sort"));
    }
    static const vector<string> kSortKeys = {"score", "tempo", "bars", "id"};
    if (find(kSortKeys.begin(), kSortKeys.end(), mode) == kSortKeys.end()) {
        return failWith(Status::BadArg);
    }
    const vector<Track> rows = filterTracks(registry.allTracks(), instrument,
                                            hasMinLevel, minLevel,
                                            hasMaxTempo, maxTempo, mode);
    Outcome outcome;
    outcome.lines = renderFilter(rows);
    return outcome;
}

Outcome handleLeaderboard(const Args &args, const Registry &registry) {
    i64 limit = 0;
    if (!toInt(args.get("k"), 1, kMaxAbs, limit)) {
        return failWith(Status::BadArg);
    }
    const vector<Track> rows = topK(registry.allTracks(), limit);
    if (rows.empty()) {
        return failWith(Status::Empty);
    }
    Outcome outcome;
    outcome.lines = renderLeaderboard(rows);
    return outcome;
}

Outcome handleInspect(const Args &args, const Registry &registry) {
    const Track *track = registry.lookup(args.get("id"));
    if (track == nullptr) {
        return failWith(Status::NotFound);
    }
    Outcome outcome;
    outcome.lines.push_back(renderTrack(*track));
    return outcome;
}

Outcome dispatchCommand(const string &cmd, const Args &args, OperationEngine &engine,
                        const Registry &registry, const JournalLog &journal) {
    if (cmd == "REGISTER") {
        return engine.registerTrack(args);
    }
    if (cmd == "UPDATE") {
        return engine.updateTrack(args);
    }
    if (cmd == "REMOVE") {
        return engine.removeTrack(args);
    }
    if (cmd == "ROLLBACK") {
        return engine.rollback(args);
    }
    if (cmd == "FILTER") {
        return handleFilter(args, registry);
    }
    if (cmd == "LEADERBOARD") {
        return handleLeaderboard(args, registry);
    }
    if (cmd == "INSPECT") {
        return handleInspect(args, registry);
    }
    if (cmd == "REPORT") {
        return renderReport(registry, journal);
    }
    return failWith(Status::UnknownCmd);
}

int runEngine() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        string cmd;
        vector<string> tokens;
        Status err = Status::Ok;
        if (!splitLine(line, cmd, tokens, err)) {
            if (err != Status::Ok) {
                cout << "ERR " << statusCode(err) << "\n";
            }
            continue;
        }
        if (cmd == "EXIT" || cmd == "QUIT") {
            if (!tokens.empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        if (!knownCommand(cmd)) {
            cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        Args args;
        if (!decodeArgs(tokens, allowedKeys(cmd), requiredKeys(cmd), args, err)) {
            cout << "ERR " << statusCode(err) << "\n";
            continue;
        }
        const Outcome outcome = dispatchCommand(cmd, args, engine, registry, journal);
        if (outcome.status != Status::Ok) {
            cout << "ERR " << statusCode(outcome.status) << "\n";
            continue;
        }
        for (const string &out : outcome.lines) {
            cout << out << "\n";
        }
    }
    return 0;
}

}  // namespace

int main() {
    return runEngine();
}
