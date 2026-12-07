#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> handleCommand(const ParsedLine &parsed, Registry &registry,
                                    Journal &journal) {
    const string &command = parsed.command;
    if (command == "REGISTER") {
        return registerProfile(registry, journal, parsed.args);
    }
    if (command == "ADDEX") {
        return addExerciseCommand(registry, journal, parsed.args);
    }
    if (command == "PLAN") {
        return generatePlan(registry, parsed.args);
    }
    if (command == "LOG") {
        return logSession(registry, journal, parsed.args);
    }
    if (command == "REPORT") {
        requireKeys(parsed.args, {"user"});
        const Profile *profile = registry.getProfile(parsed.args.at("user"));
        if (profile == nullptr) {
            throw EngineError("NOT_FOUND");
        }
        return reportLines(*profile);
    }
    if (command == "LEADERBOARD") {
        requireKeys(parsed.args, {"metric", "limit"});
        string metric = decodeChoice(parsed.args, "metric", METRICS);
        i64 limit = decodeInt(parsed.args, "limit", 1, 20);
        vector<RankRow> rows = leaderboard(registry, metric, static_cast<size_t>(limit));
        return leaderboardLines(metric, rows);
    }
    if (command == "ROLLBACK") {
        requireKeys(parsed.args, {"steps"});
        i64 steps = decodeInt(parsed.args, "steps", 1, 100);
        size_t restored = journal.rollback(registry, static_cast<size_t>(steps));
        vector<string> lines;
        lines.push_back("OK ROLLBACK steps=" + to_string(steps)
            + " restored=" + to_string(restored));
        return lines;
    }
    throw EngineError("COMMAND");
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        try {
            ParsedLine parsed = parseLine(line);
            if (parsed.command.empty()) {
                continue;
            }
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                if (!parsed.args.empty()) {
                    throw EngineError("ARGS");
                }
                break;
            }
            vector<string> output = handleCommand(parsed, registry, journal);
            for (const string &text : output) {
                cout << text << '\n';
            }
        } catch (const EngineError &failure) {
            cout << "ERR " << failure.errorCode << '\n';
        }
    }
    return 0;
}
