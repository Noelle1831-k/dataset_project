#include "app.hpp"

std::string unitLine(const Unit &unit) {
    std::string status = unit.active && unit.troops > 0 ? "ACTIVE" : "INACTIVE";
    return "UNIT " + unit.id + " " + unit.kind + " " + std::to_string(unit.attack) +
        " " + std::to_string(unit.defense) + " " + std::to_string(unit.troops) +
        " " + std::to_string(unit.sector) + " " + terrainOf(unit.sector) + " " +
        status + " " + std::to_string(unitPower(unit));
}

std::string runQuery(GameState &state, const std::vector<std::string> &args) {
    if (!state.initialized) {
        return fail("E_STATE");
    }
    if (args.empty()) {
        return fail("E_ARGS");
    }
    const std::string &mode = args[0];
    if (mode == "list") {
        if (args.size() != 1) {
            return fail("E_ARGS");
        }
        std::vector<Unit *> units = activeUnits(state);
        std::string output = "COUNT " + std::to_string(units.size());
        for (std::size_t i = 0; i < units.size(); ++i) {
            output += "\n" + unitLine(*units[i]);
        }
        return output;
    }
    if (mode == "unit") {
        if (args.size() != 2 || !parseId(args[1])) {
            return fail("E_ARGS");
        }
        Unit *unit = findUnit(state, args[1]);
        if (unit == nullptr) {
            return fail("E_NOID");
        }
        return unitLine(*unit);
    }
    if (mode == "sector") {
        int sector = 0;
        if (args.size() != 2 || !parseSector(args[1], sector)) {
            return fail("E_ARGS");
        }
        std::vector<Unit *> units = sectorUnits(state, sector);
        long long troops = 0;
        for (std::size_t i = 0; i < units.size(); ++i) {
            troops += units[i]->troops;
        }
        return "SECTOR " + std::to_string(sector) + " " + terrainOf(sector) + " " +
            std::to_string(units.size()) + " " + std::to_string(troops) + " " +
            std::to_string(armyPower(state, sector));
    }
    if (mode == "kind") {
        if (args.size() != 2 || !parseKind(args[1])) {
            return fail("E_ARGS");
        }
        std::vector<Unit *> units = activeUnits(state);
        long long count = 0;
        long long troops = 0;
        long long power = 0;
        for (std::size_t i = 0; i < units.size(); ++i) {
            if (units[i]->kind != args[1]) {
                continue;
            }
            count += 1;
            troops += units[i]->troops;
            power += unitPower(*units[i]);
        }
        return "KIND " + args[1] + " " + std::to_string(count) + " " +
            std::to_string(troops) + " " + std::to_string(power);
    }
    return fail("E_ARGS");
}
