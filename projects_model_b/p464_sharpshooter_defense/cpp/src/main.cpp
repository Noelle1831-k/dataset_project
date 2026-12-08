#include "common.hpp"

using namespace std;
using namespace engine;

static bool validSniperSort(const string& key) {
    return key == "id" || key == "score" || key == "kills" || key == "ammo";
}

static bool validEnemySort(const string& key) {
    return key == "id" || key == "hp" || key == "progress" || key == "lane";
}

static vector<string> reportCommand(const vector<string>& tokens,
                                    const Registry& registry) {
    if (!registry.inited) {
        return {"ERR NOT_INIT"};
    }
    if (tokens.size() < 2) {
        return {"ERR SYNTAX"};
    }
    const string& mode = tokens[1];
    if (mode == "SUMMARY") {
        if (tokens.size() != 2) {
            return {"ERR SYNTAX"};
        }
        return {formatSummary(buildSummary(registry))};
    }
    if (mode == "RANK") {
        if (tokens.size() != 3) {
            return {"ERR SYNTAX"};
        }
        i64 topk = 0;
        if (!parseInteger(tokens[2], 1, 50, topk)) {
            return {"ERR BAD_ARG"};
        }
        vector<const Sniper*> rows =
            rankSnipers(registry, static_cast<int>(topk));
        return {"REPORT RANK count=" + to_string(rows.size()) + " " +
                formatRank(rows)};
    }
    if (mode != "FILTER") {
        return {"ERR UNKNOWN_CMD"};
    }
    if (tokens.size() != 7) {
        return {"ERR SYNTAX"};
    }
    const string& role = tokens[2];
    if (role != "SNIPER" && role != "ENEMY") {
        return {"ERR BAD_ROLE"};
    }
    i64 lane = 0;
    i64 minimum = 0;
    if (!parseInteger(tokens[3], 0, 5, lane) ||
        !parseInteger(tokens[4], 0, 100000, minimum)) {
        return {"ERR BAD_ARG"};
    }
    const string& sortKey = tokens[5];
    bool sortValid = role == "SNIPER" ? validSniperSort(sortKey)
                                      : validEnemySort(sortKey);
    if (!sortValid) {
        return {"ERR BAD_SORT"};
    }
    i64 limit = 0;
    if (!parseInteger(tokens[6], 1, 50, limit)) {
        return {"ERR BAD_ARG"};
    }
    if (role == "SNIPER") {
        vector<const Sniper*> rows =
            filterSnipers(registry, static_cast<int>(lane), minimum,
                          sortKey, static_cast<int>(limit));
        return {"REPORT FILTER role=SNIPER count=" + to_string(rows.size()) +
                " " + formatSniperRows(rows)};
    }
    vector<const Enemy*> rows =
        filterEnemies(registry, static_cast<int>(lane), minimum,
                      sortKey, static_cast<int>(limit));
    return {"REPORT FILTER role=ENEMY count=" + to_string(rows.size()) + " " +
            formatEnemyRows(rows)};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        const string& command = tokens[0];
        string output;
        vector<string> reports;
        bool stop = false;
        if (command == "EXIT" || command == "QUIT") {
            stop = true;
        } else if (command == "INIT") {
            output = engine.initialize(tokens);
        } else if (command == "REGISTER") {
            output = engine.registerSniper(tokens);
        } else if (command == "SPAWN") {
            output = engine.spawn(tokens);
        } else if (command == "ENGAGE") {
            output = engine.engage(tokens);
        } else if (command == "STEP") {
            output = engine.step(tokens);
        } else if (command == "ROLLBACK") {
            output = engine.rollback(tokens);
        } else if (command == "REPORT") {
            reports = reportCommand(tokens, registry);
        } else {
            output = "ERR UNKNOWN_CMD";
        }
        if (!output.empty()) {
            cout << output << '\n';
        }
        for (const string& report : reports) {
            cout << report << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
