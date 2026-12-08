#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct InitPacket {
    string terrain;
    i64 supplies = 0;
    i64 morale = 0;
};

struct RegisterPacket {
    string id;
    string unit;
    i64 strength = 0;
    i64 sector = 0;
    string stance;
};

struct UpdatePacket {
    string id;
    bool hasStrength = false;
    bool hasSector = false;
    bool hasStance = false;
    i64 strength = 0;
    i64 sector = 0;
    string stance;
};

struct FilterPacket {
    SquadFilter filter;
    string mode = "score";
    bool hasTop = false;
    int top = 0;
};

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

bool allowedChoice(const vector<string> &choices, const string &value) {
    return find(choices.begin(), choices.end(), value) != choices.end();
}

bool parseInit(const map<string, string> &args, InitPacket &packet) {
    if (!exactKeys(args, {"terrain", "supplies", "morale"})) return false;
    auto terrain = TERRAIN_FACTOR.find(args.at("terrain"));
    if (terrain == TERRAIN_FACTOR.end()) return false;
    bool hasSupplies = false;
    bool hasMorale = false;
    if (!optionalInt(args, "supplies", 0, 1000, packet.supplies, hasSupplies)) return false;
    if (!optionalInt(args, "morale", 0, 100, packet.morale, hasMorale)) return false;
    packet.terrain = args.at("terrain");
    return true;
}

bool parseRegister(const map<string, string> &args, RegisterPacket &packet) {
    if (!exactKeys(args, {"id", "type", "strength", "sector", "stance"})) return false;
    if (!validId(args.at("id")) || !allowedChoice(UNIT_TYPES, args.at("type")) ||
        !allowedChoice(STANCES, args.at("stance"))) return false;
    bool hasStrength = false;
    bool hasSector = false;
    if (!optionalInt(args, "strength", 1, 1000, packet.strength, hasStrength)) return false;
    if (!optionalInt(args, "sector", 1, 9, packet.sector, hasSector)) return false;
    packet.id = args.at("id");
    packet.unit = args.at("type");
    packet.stance = args.at("stance");
    return true;
}

bool parseUpdate(const map<string, string> &args, UpdatePacket &packet) {
    if (!exactKeys(args, {"id"}, {"strength", "sector", "stance"})) return false;
    if (!validId(args.at("id"))) return false;
    if (!optionalInt(args, "strength", 1, 1000, packet.strength, packet.hasStrength)) return false;
    if (!optionalInt(args, "sector", 1, 9, packet.sector, packet.hasSector)) return false;
    auto stance = args.find("stance");
    if (stance != args.end()) {
        if (!allowedChoice(STANCES, stance->second)) return false;
        packet.hasStance = true;
        packet.stance = stance->second;
    }
    packet.id = args.at("id");
    return packet.hasStrength || packet.hasSector || packet.hasStance;
}

bool parseFilter(const map<string, string> &args, FilterPacket &packet) {
    vector<string> allowed = {"type", "stance", "sector", "min_strength",
                              "max_strength", "sort", "top"};
    if (!exactKeys(args, {}, allowed)) return false;
    auto type = args.find("type");
    if (type != args.end()) {
        if (!allowedChoice(UNIT_TYPES, type->second)) return false;
        packet.filter.hasType = true;
        packet.filter.type = type->second;
    }
    auto stance = args.find("stance");
    if (stance != args.end()) {
        if (!allowedChoice(STANCES, stance->second)) return false;
        packet.filter.hasStance = true;
        packet.filter.stance = stance->second;
    }
    i64 sector = 0;
    i64 low = 0;
    i64 high = 0;
    i64 top = 0;
    if (!optionalInt(args, "sector", 1, 9, sector, packet.filter.hasSector)) return false;
    if (!optionalInt(args, "min_strength", 0, 1000, low, packet.filter.hasMin)) return false;
    if (!optionalInt(args, "max_strength", 0, 1000, high, packet.filter.hasMax)) return false;
    if (!optionalInt(args, "top", 1, 50, top, packet.hasTop)) return false;
    if (packet.filter.hasMin && packet.filter.hasMax && low > high) return false;
    packet.filter.sector = sector;
    packet.filter.minStrength = low;
    packet.filter.maxStrength = high;
    packet.top = static_cast<int>(top);
    auto mode = args.find("sort");
    if (mode != args.end()) packet.mode = mode->second;
    if (packet.mode != "name" && packet.mode != "strength" && packet.mode != "score") return false;
    return true;
}

Outcome handleCommand(OperationEngine &ops, GameState &state, Registry &registry,
                      const string &line) {
    Lexed lexed = lexLine(line);
    if (!lexed.ok) return {{"ERR " + lexed.code}, false};
    const string &cmd = lexed.cmd;
    const map<string, string> &args = lexed.args;
    if (cmd == "EXIT" || cmd == "QUIT") {
        if (!args.empty()) return {{"ERR ARG"}, false};
        return {{}, true};
    }
    if (cmd == "INIT") {
        InitPacket packet;
        if (!parseInit(args, packet)) return {{"ERR ARG"}, false};
        ops.initialize(packet.terrain, packet.supplies, packet.morale);
        ostringstream out;
        out << "OK INIT terrain=" << packet.terrain << " supplies=" << packet.supplies
            << " morale=" << packet.morale;
        return {{out.str()}, false};
    }
    if (cmd != "REGISTER" && cmd != "UPDATE" && cmd != "ENGAGE" &&
        cmd != "ROLLBACK" && cmd != "FILTER" && cmd != "REPORT") {
        return {{"ERR UNKNOWN"}, false};
    }
    if (!state.initialized) return {{"ERR STATE"}, false};

    if (cmd == "REGISTER") {
        RegisterPacket packet;
        if (!parseRegister(args, packet)) return {{"ERR ARG"}, false};
        Result result = ops.registerSquad(packet.id, packet.unit, packet.strength,
                                          packet.sector, packet.stance);
        if (!result.ok) return {{"ERR " + result.code}, false};
        ostringstream out;
        out << "OK REGISTER id=" << result.data.at("id") << " type=" << result.data.at("type")
            << " strength=" << result.data.at("strength") << " sector=" << result.data.at("sector")
            << " stance=" << result.data.at("stance") << " total=" << result.data.at("total");
        return {{out.str()}, false};
    }
    if (cmd == "UPDATE") {
        UpdatePacket packet;
        if (!parseUpdate(args, packet)) return {{"ERR ARG"}, false};
        Result result = ops.update(packet.id, packet.hasStrength, packet.strength,
                                   packet.hasSector, packet.sector,
                                   packet.hasStance, packet.stance);
        if (!result.ok) return {{"ERR " + result.code}, false};
        ostringstream out;
        out << "OK UPDATE id=" << result.data.at("id") << " strength=" << result.data.at("strength")
            << " sector=" << result.data.at("sector") << " stance=" << result.data.at("stance")
            << " total=" << result.data.at("total");
        return {{out.str()}, false};
    }
    if (cmd == "ENGAGE") {
        if (!exactKeys(args, {"sector", "enemy"})) return {{"ERR ARG"}, false};
        i64 sector = 0;
        i64 enemy = 0;
        bool hasSector = false;
        bool hasEnemy = false;
        if (!optionalInt(args, "sector", 1, 9, sector, hasSector) ||
            !optionalInt(args, "enemy", 1, 1000, enemy, hasEnemy)) return {{"ERR ARG"}, false};
        Result result = ops.engage(sector, enemy);
        if (!result.ok) return {{"ERR " + result.code}, false};
        ostringstream out;
        out << "OK ENGAGE sector=" << result.data.at("sector") << " enemy="
            << result.data.at("enemy") << " result=" << result.data.at("result")
            << " force=" << result.data.at("force") << " enemy_power="
            << result.data.at("enemy_power") << " casualties=" << result.data.at("casualties")
            << " routed=" << result.data.at("routed") << " supplies="
            << result.data.at("supplies") << " morale=" << result.data.at("morale")
            << " battles=" << result.data.at("battles");
        return {{out.str()}, false};
    }
    if (cmd == "ROLLBACK") {
        if (!exactKeys(args, {"steps"})) return {{"ERR ARG"}, false};
        i64 steps = 0;
        bool hasSteps = false;
        if (!optionalInt(args, "steps", 1, 50, steps, hasSteps)) return {{"ERR ARG"}, false};
        Result result = ops.rollback(static_cast<int>(steps));
        if (!result.ok) return {{"ERR " + result.code}, false};
        ostringstream out;
        out << "OK ROLLBACK steps=" << result.data.at("steps") << " depth="
            << result.data.at("depth") << " total=" << result.data.at("total")
            << " supplies=" << result.data.at("supplies") << " morale="
            << result.data.at("morale");
        return {{out.str()}, false};
    }
    if (cmd == "FILTER") {
        FilterPacket packet;
        if (!parseFilter(args, packet)) return {{"ERR ARG"}, false};
        vector<Squad> rows = query(registry.all(), packet.filter, packet.mode,
                                   packet.hasTop, packet.top);
        vector<string> lines;
        lines.push_back("OK FILTER count=" + number(static_cast<i64>(rows.size())));
        for (const Squad &row : rows) lines.push_back(formatSquad(row));
        return {lines, false};
    }
    if (!args.empty()) return {{"ERR ARG"}, false};
    return {{formatReport(evaluateMetrics(state, registry.all()))}, false};
}
}  // namespace

int main() {
    GameState state;
    Registry registry;
    JournalLog journal;
    OperationEngine ops(state, registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        Outcome outcome = handleCommand(ops, state, registry, line);
        for (const string &output : outcome.lines) cout << output << '\n';
        if (outcome.stop) break;
    }
    return 0;
}
