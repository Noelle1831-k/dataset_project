#include "app.hpp"
#include <algorithm>
#include <iostream>
using namespace std;

static void fail(const string &code) {
    cout << "ERR " << code << "\n";
}

static const char *errorName(int code) {
    switch (code) {
        case mutations::ARG: return "ARG";
        case mutations::TYPE: return "TYPE";
        case mutations::SLOT: return "SLOT";
        case mutations::DUP: return "DUP";
        case mutations::RESOURCE: return "RESOURCE";
        case mutations::NOTFOUND: return "NOTFOUND";
        case mutations::MAXLEVEL: return "MAXLEVEL";
        case mutations::LIMIT: return "LIMIT";
        default: return "ARG";
    }
}

static void printQuery(const store::Town &town,
                       const vector<string> &args) {
    if (args.size() != 2) {
        fail("ARG");
        return;
    }
    if (args[0] != "ALL" && store::typeIndex(args[0]) < 0) {
        fail("TYPE");
        return;
    }
    int minLevel = 0;
    if (!parser::parseInteger(args[1], 0, MAX_LEVEL, minLevel)) {
        fail("ARG");
        return;
    }
    vector<query::QueryRow> rows = query::queryRows(town, args[0], minLevel);
    cout << "OK QUERY " << rows.size() << "\n";
    for (const query::QueryRow &row : rows) {
        cout << "B " << row.id << " " << row.type << " " << row.slot
             << " " << row.level << " " << row.score << "\n";
    }
}

static void printRank(const store::Town &town,
                      const vector<string> &args) {
    if (args.size() != 1) {
        fail("ARG");
        return;
    }
    int limit = 0;
    if (!parser::parseInteger(args[0], 1, MAX_SLOTS, limit)) {
        fail("ARG");
        return;
    }
    vector<ranking::RankRow> rows = ranking::rankRows(town, limit);
    cout << "OK RANK " << rows.size() << "\n";
    for (size_t index = 0; index < rows.size(); ++index) {
        cout << index + 1 << " " << rows[index].id << " "
             << rows[index].score << "\n";
    }
}

static void printStats(const store::Town &town,
                       const vector<string> &args) {
    if (!args.empty()) {
        fail("ARG");
        return;
    }
    analytics::TownStats stats = analytics::townStats(town);
    cout << "OK STATS\n";
    cout << "GOLD " << stats.gold << "\n";
    cout << "WOOD " << stats.wood << "\n";
    cout << "MANA " << stats.mana << "\n";
    cout << "TURN " << stats.turn << " " << stats.maxTurn << "\n";
    cout << "POP " << stats.population << "\n";
    cout << "HAPPY " << stats.happiness << "\n";
    cout << "PEAK " << stats.peakPop << "\n";
    cout << "BUILDINGS " << stats.buildings << "\n";
    cout << "AVG_LEVEL " << stats.averageLevel << "\n";
    cout << "TOTAL_SCORE " << stats.totalScore << "\n";
    cout << "TOP_SCORE " << stats.topScore << "\n";
    cout << "QUESTS " << stats.quests << "\n";
}

static void printState(const store::Town &town,
                       const vector<string> &args) {
    if (!args.empty()) {
        fail("ARG");
        return;
    }
    cout << "OK STATE\n";
    cout << "RES " << town.gold << " " << town.wood << " " << town.mana
         << "\n";
    cout << "TURN " << town.turn << " " << town.maxTurn << "\n";
    cout << "POP " << town.population << "\n";
    cout << "HAPPY " << town.happiness << "\n";
    cout << "BUILDINGS " << town.buildings.size() << "\n";
    vector<store::Building> sorted = town.buildings;
    sort(sorted.begin(), sorted.end(),
         [](const store::Building &left, const store::Building &right) {
             return left.id < right.id;
         });
    for (const store::Building &item : sorted) {
        cout << "B " << item.id << " " << item.type << " " << item.slot
             << " " << item.level << "\n";
    }
}

static void handleBuild(store::Town &town, history::History &undo,
                        const vector<string> &args) {
    if (args.size() != 3) {
        fail("ARG");
        return;
    }
    int id = 0;
    int slot = 0;
    if (!parser::parseInteger(args[0], 1, 999999, id) ||
        !parser::parseInteger(args[2], 1, MAX_SLOTS, slot)) {
        fail("ARG");
        return;
    }
    store::Town snapshot = store::cloneTown(town);
    int code = mutations::build(town, id, args[1], slot);
    if (code == mutations::OK) {
        history::push(undo, snapshot);
        cout << "OK BUILD " << id << "\n";
    } else {
        fail(errorName(code));
    }
}

static void handleUpgrade(store::Town &town, history::History &undo,
                          const vector<string> &args) {
    if (args.size() != 1) {
        fail("ARG");
        return;
    }
    int id = 0;
    if (!parser::parseInteger(args[0], 1, 999999, id)) {
        fail("ARG");
        return;
    }
    store::Town snapshot = store::cloneTown(town);
    int code = mutations::upgrade(town, id);
    if (code == mutations::OK) {
        history::push(undo, snapshot);
        const store::Building *item = store::findById(town, id);
        cout << "OK UPGRADE " << id << " " << item->level << "\n";
    } else {
        fail(errorName(code));
    }
}

static void handleDemolish(store::Town &town, history::History &undo,
                           const vector<string> &args) {
    if (args.size() != 1) {
        fail("ARG");
        return;
    }
    int id = 0;
    if (!parser::parseInteger(args[0], 1, 999999, id)) {
        fail("ARG");
        return;
    }
    store::Town snapshot = store::cloneTown(town);
    mutations::DemolishResult result = mutations::demolish(town, id);
    if (result.code == mutations::OK) {
        history::push(undo, snapshot);
        cout << "OK DEMOLISH " << id << " " << result.refund << "\n";
    } else {
        fail(errorName(result.code));
    }
}

static void handleTick(store::Town &town, history::History &undo,
                       const vector<string> &args) {
    if (args.size() != 1) {
        fail("ARG");
        return;
    }
    int turns = 0;
    if (!parser::parseInteger(args[0], 1, 1000, turns)) {
        fail("ARG");
        return;
    }
    store::Town snapshot = store::cloneTown(town);
    mutations::TickResult result = mutations::tick(town, turns);
    if (result.code == mutations::OK) {
        history::push(undo, snapshot);
        cout << "OK TICK " << turns << " G " << result.town.gold
             << " W " << result.town.wood << " M " << result.town.mana
             << " P " << result.town.population << " H "
             << result.town.happiness << "\n";
    } else {
        fail(errorName(result.code));
    }
}

static void dispatch(store::Town &town, history::History &undo,
                     const string &cmd, const vector<string> &args) {
    if (cmd == "INIT") {
        if (args.size() != 4) {
            fail("ARG");
            return;
        }
        int gold = 0;
        int wood = 0;
        int mana = 0;
        int maxTurn = 0;
        if (!parser::parseInteger(args[0], 0, 1000000000, gold) ||
            !parser::parseInteger(args[1], 0, 1000000000, wood) ||
            !parser::parseInteger(args[2], 0, 1000000000, mana) ||
            !parser::parseInteger(args[3], 1, 100000, maxTurn)) {
            fail("ARG");
            return;
        }
        store::resetTown(town, gold, wood, mana, maxTurn);
        history::clear(undo);
        cout << "OK INIT\n";
        return;
    }
    if (!town.initialized) {
        fail("NO_INIT");
        return;
    }
    if (cmd == "BUILD") {
        handleBuild(town, undo, args);
    } else if (cmd == "UPGRADE") {
        handleUpgrade(town, undo, args);
    } else if (cmd == "DEMOLISH") {
        handleDemolish(town, undo, args);
    } else if (cmd == "TICK") {
        handleTick(town, undo, args);
    } else if (cmd == "QUERY") {
        printQuery(town, args);
    } else if (cmd == "RANK") {
        printRank(town, args);
    } else if (cmd == "STATS") {
        printStats(town, args);
    } else if (cmd == "STATE") {
        printState(town, args);
    } else if (cmd == "UNDO") {
        if (!args.empty()) {
            fail("ARG");
        } else {
            store::Town restored;
            if (history::undo(undo, restored)) {
                town = restored;
                cout << "OK UNDO\n";
            } else {
                fail("EMPTY");
            }
        }
    } else {
        fail("CMD");
    }
}

int main(void) {
    store::Town town;
    history::History undo;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string cmd = parser::commandKey(tokens);
        if (cmd == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        dispatch(town, undo, cmd, args);
    }
    return 0;
}
