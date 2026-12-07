#include "app.hpp"

bool matchesSector(const Ship &ship, int sector) {
    if (sector < 0) {
        return true;
    }
    return ship.sector == sector;
}

std::vector<Ship> selectShips(Armada &state, int sector) {
    std::vector<Ship> ships;
    std::vector<std::string> ids = orderedIds(state);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Ship *ship = findShip(state, ids[i]);
        if (ship == nullptr) {
            continue;
        }
        if (!matchesSector(*ship, sector)) {
            continue;
        }
        ships.push_back(*ship);
    }
    return ships;
}

std::string sectorLabel(int sector) {
    if (sector < 0) {
        return "*";
    }
    return std::to_string(sector);
}

void cmdQuery(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 1) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int sector = 0;
    if (!parseSector(args[0], sector)) {
        out.push_back("ERR RANGE");
        return;
    }
    std::vector<Ship> ships = selectShips(state, sector);
    out.push_back("OK QUERY " + sectorLabel(sector) + " n=" + std::to_string(ships.size()));
    for (std::size_t i = 0; i < ships.size(); i += 1) {
        out.push_back(formatShipLine(ships[i]));
    }
}
