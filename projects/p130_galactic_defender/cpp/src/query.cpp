#include "app.hpp"

using namespace std;

static OpResult query_result(const string &message) {
    OpResult result;
    result.ok = true;
    result.message = message;
    return result;
}

static OpResult query_error(const string &message) {
    OpResult result;
    result.ok = false;
    result.message = message;
    return result;
}

static OpResult query_ship(const GameState &state,
                           const vector<string> &args) {
    if ((int)args.size() != 1) {
        return query_error("ERR BAD_ARG");
    }
    int ship_id = 0;
    if (!parser::parse_bounded(args[0], 1, 999999, ship_id)) {
        return query_error("ERR BAD_ARG");
    }
    const Ship *ship = find_ship(state, ship_id);
    if (ship == NULL) {
        return query_error("ERR UNKNOWN_SHIP");
    }
    string message = "SHIP " + to_string(ship->id) + " " +
        to_string(ship->planet) + " " + to_string(ship->attack) + " " +
        to_string(ship->hull) + " " + to_string(ship->fuel) + " " +
        to_string(ship->kills) + " " + to_string(ship->alive);
    return query_result(message);
}

static OpResult query_planet(const GameState &state,
                             const vector<string> &args) {
    if ((int)args.size() != 1) {
        return query_error("ERR BAD_ARG");
    }
    int planet = 0;
    if (!parser::parse_int(args[0], planet)) {
        return query_error("ERR BAD_ARG");
    }
    if (planet < 1 || planet > state.planet_count) {
        return query_error("ERR PLANET");
    }
    vector<int> ids = ship_ids_at(state, planet);
    string message = "PLANET " + to_string(planet) + " " +
        to_string(planet_value(planet, state.planet_count)) + " " +
        to_string((int)ids.size());
    for (int i = 0; i < (int)ids.size(); i += 1) {
        message += " " + to_string(ids[i]);
    }
    return query_result(message);
}

static OpResult query_top(const GameState &state,
                          const vector<string> &args) {
    if ((int)args.size() != 1) {
        return query_error("ERR BAD_ARG");
    }
    int count = 0;
    if (!parser::parse_int(args[0], count)) {
        return query_error("ERR BAD_ARG");
    }
    if (count < 0 || count > 512) {
        return query_error("ERR BAD_ARG");
    }
    vector<RankItem> entries = rank_ships(state);
    int limit = count;
    if (limit > (int)entries.size()) {
        limit = (int)entries.size();
    }
    string message = "RANK " + to_string(limit);
    int index = 0;
    while (index < limit) {
        const RankItem &item = entries[index];
        message += "\nRANK " + to_string(index + 1) + " " +
            to_string(item.id) + " " + to_string(item.score) + " " +
            to_string(item.kills) + " " + to_string(item.attack) + " " +
            to_string(item.hull) + " " + to_string(item.planet);
        index += 1;
    }
    return query_result(message);
}

static OpResult query_stats(const GameState &state,
                            const vector<string> &args) {
    if (!args.empty()) {
        return query_error("ERR BAD_ARG");
    }
    Analytics stats = compute_stats(state);
    string message = "STATS " + to_string(stats.ships) + " " +
        to_string(stats.alive) + " " + to_string(stats.total_attack) + " " +
        to_string(stats.total_hull) + " " + to_string(stats.total_fuel) + " " +
        to_string(stats.kills) + " " + to_string(stats.mean_attack) + " " +
        to_string(stats.median_attack) + " " + to_string(stats.best_planet) +
        " " + to_string(stats.best_score);
    return query_result(message);
}

OpResult handle_query(const GameState &state,
                      const vector<string> &args) {
    if (args.empty()) {
        return query_error("ERR BAD_ARG");
    }
    string kind = parser::upper(args[0]);
    vector<string> rest;
    for (int i = 1; i < (int)args.size(); i += 1) {
        rest.push_back(args[i]);
    }
    if (kind == "SHIP") {
        return query_ship(state, rest);
    }
    if (kind == "PLANET") {
        return query_planet(state, rest);
    }
    if (kind == "TOP") {
        return query_top(state, rest);
    }
    if (kind == "STATS") {
        return query_stats(state, rest);
    }
    return query_error("ERR BAD_SYNTAX");
}
