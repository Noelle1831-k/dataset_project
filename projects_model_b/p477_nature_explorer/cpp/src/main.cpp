#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> failure(const string &code) {
    return vector<string>{"ERR " + code};
}

bool knownCommand(const string &command) {
    static const vector<string> KNOWN = {
        "SPECIES", "OBSERVE", "UPDATE", "REMOVE", "ROLLBACK",
        "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
    return find(KNOWN.begin(), KNOWN.end(), command) != KNOWN.end();
}

void emit(const vector<string> &lines) {
    for (const string &line : lines) {
        cout << line << '\n';
    }
}

vector<string> dispatch(OperationEngine &engine, const Registry &registry,
                        const string &command,
                        const map<string, string> &kv) {
    if (command == "SPECIES") {
        OpResult result = engine.registerSpecies(kv);
        if (!result.ok) {
            return failure(result.code);
        }
        return vector<string>{"OK SPECIES sid=" + result.id +
                              " rarity=" + to_string(result.value)};
    }
    if (command == "OBSERVE") {
        OpResult result = engine.observe(kv);
        if (!result.ok) {
            return failure(result.code);
        }
        return vector<string>{"OK OBSERVE oid=" + result.id +
                              " points=" + to_string(result.value)};
    }
    if (command == "UPDATE") {
        OpResult result = engine.update(kv);
        if (!result.ok) {
            return failure(result.code);
        }
        return vector<string>{"OK UPDATE oid=" + result.id +
                              " points=" + to_string(result.value)};
    }
    if (command == "REMOVE") {
        OpResult result = engine.remove(kv);
        if (!result.ok) {
            return failure(result.code);
        }
        return vector<string>{"OK REMOVE oid=" + result.id};
    }
    if (command == "ROLLBACK") {
        OpResult result = engine.rollback(kv);
        if (!result.ok) {
            return failure(result.code);
        }
        return vector<string>{"OK ROLLBACK undone=" + to_string(result.undone) +
                              " depth=" + to_string(result.depth)};
    }
    if (command == "REPORT") {
        Filters filters;
        if (!parseFilters(kv, true, filters)) {
            return failure("BAD_ARG");
        }
        vector<Observation> chosen = selectObservations(registry, filters);
        Summary summary = summarize(registry, chosen);
        return vector<string>{renderReport(summary)};
    }
    if (command == "LEADERBOARD") {
        if (kv.count("n") == 0) {
            return failure("BAD_ARG");
        }
        i64 limit = 0;
        if (!toInt(kv.at("n"), 1, MAX_LEADERBOARD, limit)) {
            return failure("BAD_ARG");
        }
        map<string, string> rest;
        for (const auto &pair : kv) {
            if (pair.first != "n") {
                rest[pair.first] = pair.second;
            }
        }
        Filters filters;
        if (!parseFilters(rest, false, filters)) {
            return failure("BAD_ARG");
        }
        vector<RankRow> rows = rankSpecies(registry, limit, filters);
        if (rows.empty()) {
            return failure("EMPTY");
        }
        return renderLeaderboard(rows);
    }
    return failure("UNKNOWN_CMD");
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = splitLine(raw);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        if (!knownCommand(command)) {
            cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            vector<string> rest(tokens.begin() + 1, tokens.end());
            map<string, string> extra;
            if (parseTokens(rest, extra) && extra.empty()) {
                break;
            }
            cout << "ERR BAD_ARG\n";
            continue;
        }
        map<string, string> kv;
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (!parseTokens(args, kv)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        emit(dispatch(engine, registry, command, kv));
    }
    return 0;
}
