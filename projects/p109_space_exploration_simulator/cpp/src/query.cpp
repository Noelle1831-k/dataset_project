#include "app.hpp"

namespace {

vector<string> queryShips(Game &game, const vector<string> &tokens) {
    vector<Ship> chosen;
    if (tokens.size() == 2) {
        chosen = rankShips(game, game.ships);
    } else if (tokens.size() == 4) {
        string mode = toUpper(tokens[2]);
        if (mode == "CLASS") {
            int cls = classIndex(tokens[3]);
            if (cls < 0) {
                return {"ERR CLASS"};
            }
            vector<Ship> filtered;
            for (size_t i = 0; i < game.ships.size(); ++i) {
                if (game.ships[i].cls == cls) {
                    filtered.push_back(game.ships[i]);
                }
            }
            chosen = rankShips(game, filtered);
        } else if (mode == "TOP") {
            int limit = 0;
            if (!parseInt(tokens[3], 1, 100, limit)) {
                return {"ERR LIMIT"};
            }
            chosen = topShips(game, game.ships, limit);
        } else {
            return {"ERR SYNTAX"};
        }
    } else {
        return {"ERR SYNTAX"};
    }
    vector<string> lines;
    for (size_t i = 0; i < chosen.size(); ++i) {
        const ShipClass *row = findShipClass(chosen[i].cls);
        lines.push_back("SHIP " + to_string(chosen[i].id) + " " + row->name + " " +
                        to_string(chosen[i].hull) + " " +
                        to_string(shipPower(game, chosen[i])));
    }
    lines.push_back("TOTAL " + to_string(chosen.size()));
    return lines;
}

vector<string> queryColonies(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR SYNTAX"};
    }
    vector<Colony> chosen = rankColonies(game.colonies);
    vector<string> lines;
    for (size_t i = 0; i < chosen.size(); ++i) {
        const Planet *row = findPlanet(chosen[i].pid);
        lines.push_back("COLONY " + to_string(chosen[i].pid) + " " + row->name + " " +
                        to_string(chosen[i].pop) + " " +
                        to_string(colonyIncome(chosen[i])));
    }
    lines.push_back("TOTAL " + to_string(chosen.size()));
    return lines;
}

vector<string> queryPlanets(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR SYNTAX"};
    }
    vector<string> lines;
    const vector<Planet> &catalog = planetCatalog();
    for (size_t i = 0; i < catalog.size(); ++i) {
        string status = findColony(game, catalog[i].id) != nullptr ? "COLONY" : "FREE";
        lines.push_back("PLANET " + to_string(catalog[i].id) + " " + catalog[i].name + " " +
                        to_string(catalog[i].dist) + " " + to_string(catalog[i].def) + " " +
                        to_string(catalog[i].yield) + " " + status);
    }
    lines.push_back("TOTAL " + to_string(catalog.size()));
    return lines;
}

vector<string> queryTechs(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR SYNTAX"};
    }
    vector<string> lines;
    const vector<Tech> &catalog = techCatalog();
    for (size_t i = 0; i < catalog.size(); ++i) {
        int tid = static_cast<int>(i) + 1;
        int level = techLevel(game, tid);
        lines.push_back("TECH " + to_string(tid) + " " + catalog[i].name + " " +
                        to_string(level) + " " + to_string(level * catalog[i].bonus));
    }
    lines.push_back("TOTAL " + to_string(catalog.size()));
    return lines;
}

}  // namespace

vector<string> cmdQuery(Game &game, const vector<string> &tokens) {
    if (!game.ready) {
        return {"ERR STATE"};
    }
    if (tokens.size() < 2) {
        return {"ERR SYNTAX"};
    }
    string kind = toUpper(tokens[1]);
    if (kind == "SHIPS") {
        return queryShips(game, tokens);
    }
    if (kind == "COLONIES") {
        return queryColonies(game, tokens);
    }
    if (kind == "PLANETS") {
        return queryPlanets(game, tokens);
    }
    if (kind == "TECHS") {
        return queryTechs(game, tokens);
    }
    return {"ERR QUERY"};
}
