#include "common.hpp"
#include <cctype>
#include <iostream>

using namespace std;
using namespace engine;

namespace {
string lowerText(string text) {
    for (char &character : text) character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    return text;
}

string getOr(const KeyMap &pairs, const string &key, const string &fallback) {
    auto found = pairs.find(key);
    return found == pairs.end() ? fallback : found->second;
}

vector<string> report(const KeyMap &pairs, const Registry &registry) {
    if (pairs.count("mode") == 0) {
        checkKeys(pairs, {});
        return {summaryLine(registry)};
    }
    string mode = lowerText(pairs.at("mode"));
    if (mode == "summary") {
        checkKeys(pairs, {"mode"});
        return {summaryLine(registry)};
    }
    if (mode == "filter") {
        checkKeys(pairs, {"mode", "field"}, {"min", "max", "order", "limit"});
        string field = pairs.at("field");
        int low = static_cast<int>(boundedInt(getOr(pairs, "min", "0"), -1, 1000));
        int high = static_cast<int>(boundedInt(getOr(pairs, "max", "100"), -1, 1000));
        string order = lowerText(getOr(pairs, "order", "desc"));
        if (order != "asc" && order != "desc") fail("range");
        int limit = static_cast<int>(boundedInt(getOr(pairs, "limit", "5"), 1, 20));
        Selection found = selectSnipers(registry.sniperList(), field, low, high,
                                         order == "desc", static_cast<size_t>(limit));
        vector<string> lines = {"REPORT mode=filter count=" + to_string(found.total)};
        for (const Sniper &sniper : found.page) lines.push_back(renderSniper(sniper));
        return lines;
    }
    if (mode == "leaderboard") {
        checkKeys(pairs, {"mode"}, {"field", "limit"});
        string field = getOr(pairs, "field", "skill");
        int limit = static_cast<int>(boundedInt(getOr(pairs, "limit", "3"), 1, 20));
        Selection found = leaderboardSnipers(registry.sniperList(), field,
                                             static_cast<size_t>(limit));
        vector<string> lines = {"REPORT mode=leaderboard count=" + to_string(found.total)};
        for (const Sniper &sniper : found.page) lines.push_back(renderSniper(sniper));
        return lines;
    }
    if (mode == "query") {
        checkKeys(pairs, {"mode", "id"});
        const Sniper *sniper = registry.findSniper(tokenId(pairs.at("id")));
        if (sniper == nullptr) fail("not_found");
        return {renderSniper(*sniper)};
    }
    if (mode == "mission") {
        checkKeys(pairs, {"mode", "id"});
        const Mission *mission = registry.findMission(tokenId(pairs.at("id")));
        if (mission == nullptr) fail("not_found");
        return {renderMission(*mission)};
    }
    fail("syntax");
}
} // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        vector<string> tokens = tokenize(line);
        string command = lowerText(tokens[0]);
        if (command == "exit" || command == "quit") break;
        try {
            KeyMap pairs = parseKv(vector<string>(tokens.begin() + 1, tokens.end()));
            vector<string> lines;
            if (command == "init") lines = operations.init(pairs);
            else if (command == "recruit") lines = operations.recruit(pairs);
            else if (command == "mission") lines = operations.mission(pairs);
            else if (command == "assign") lines = operations.assign(pairs);
            else if (command == "fire") lines = operations.fire(pairs);
            else if (command == "report") {
                if (!registry.initialized) fail("no_init");
                lines = report(pairs, registry);
            } else if (command == "rollback") {
                if (!registry.initialized) fail("no_init");
                checkKeys(pairs, {}, {"steps"});
                i64 steps = boundedInt(getOr(pairs, "steps", "1"), 1, 1000000);
                JournalLog::Rewind rewind = journal.rollback(static_cast<size_t>(steps));
                registry = rewind.state;
                lines = {"OK ROLLBACK steps=" + to_string(steps) +
                         " budget=" + to_string(registry.budget) +
                         " snipers=" + to_string(registry.snipers.size()) +
                         " missions=" + to_string(registry.missions.size()) +
                         " history=" + to_string(rewind.history - static_cast<size_t>(steps))};
            } else {
                fail("unknown_cmd");
            }
            for (const string &output : lines) cout << output << '\n';
        } catch (const CommandError &error) {
            string code = error.code;
            for (char &character : code) {
                character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
            }
            cout << "ERR " << code << '\n';
        }
    }
    return 0;
}
