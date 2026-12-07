#include "app.hpp"

using namespace std;

static OpResult success(const string &message) {
    OpResult result;
    result.ok = true;
    result.message = message;
    return result;
}

static OpResult failure(const string &message) {
    OpResult result;
    result.ok = false;
    result.message = message;
    return result;
}

OpResult op_deploy(GameState &state, History &history,
                   const vector<string> &args) {
    if ((int)args.size() != 5) {
        return failure("ERR BAD_ARG");
    }
    int ship_id = 0;
    int planet = 0;
    int attack = 0;
    int hull = 0;
    int fuel = 0;
    if (!parser::parse_bounded(args[0], 1, 999999, ship_id)) {
        return failure("ERR BAD_ARG");
    }
    if (!parser::parse_bounded(args[1], 1, state.planet_count, planet)) {
        return failure("ERR BAD_ARG");
    }
    if (!parser::parse_bounded(args[2], 1, 999, attack)) {
        return failure("ERR BAD_ARG");
    }
    if (!parser::parse_bounded(args[3], 1, 999, hull)) {
        return failure("ERR BAD_ARG");
    }
    if (!parser::parse_bounded(args[4], 0, 999, fuel)) {
        return failure("ERR BAD_ARG");
    }
    if (find_ship(state, ship_id) != NULL) {
        return failure("ERR DUP_SHIP");
    }
    if ((int)state.ships.size() >= state_capacity(state)) {
        return failure("ERR CAPACITY");
    }
    history_record(history, state);
    Ship ship = {ship_id, planet, attack, hull, fuel, 0, 1};
    add_ship(state, ship);
    return success("OK DEPLOY " + to_string(ship_id) + " " + to_string(planet));
}

OpResult op_move(GameState &state, History &history,
                 const vector<string> &args) {
    if ((int)args.size() != 2) {
        return failure("ERR BAD_ARG");
    }
    int ship_id = 0;
    int dest = 0;
    if (!parser::parse_int(args[0], ship_id) ||
        !parser::parse_int(args[1], dest)) {
        return failure("ERR BAD_ARG");
    }
    Ship *ship = find_ship(state, ship_id);
    if (ship == NULL) {
        return failure("ERR UNKNOWN_SHIP");
    }
    if (dest < 1 || dest > state.planet_count) {
        return failure("ERR PLANET");
    }
    if (ship->alive != 1) {
        return failure("ERR DEAD");
    }
    if (ship->planet == dest) {
        return failure("ERR SAME_PLANET");
    }
    int direct = abs(ship->planet - dest);
    int hops = direct;
    int wrapped = state.planet_count - direct;
    if (wrapped < hops) {
        hops = wrapped;
    }
    int cost = hops * 2 + 1;
    if (ship->fuel < cost) {
        return failure("ERR FUEL");
    }
    history_record(history, state);
    ship->fuel -= cost;
    ship->planet = dest;
    return success("OK MOVE " + to_string(ship_id) + " " + to_string(dest) +
                   " " + to_string(cost));
}

OpResult op_engage(GameState &state, History &history,
                   const vector<string> &args) {
    if ((int)args.size() != 2) {
        return failure("ERR BAD_ARG");
    }
    int attacker_id = 0;
    int target_id = 0;
    if (!parser::parse_int(args[0], attacker_id) ||
        !parser::parse_int(args[1], target_id)) {
        return failure("ERR BAD_ARG");
    }
    Ship *attacker = find_ship(state, attacker_id);
    Ship *target = find_ship(state, target_id);
    if (attacker == NULL || target == NULL) {
        return failure("ERR UNKNOWN_SHIP");
    }
    if (attacker_id == target_id) {
        return failure("ERR SELF");
    }
    if (attacker->alive != 1 || target->alive != 1) {
        return failure("ERR DEAD");
    }
    if (attacker->planet != target->planet) {
        return failure("ERR RANGE");
    }
    history_record(history, state);
    int defense = planet_value(target->planet, state.planet_count) / 2;
    int damage = attacker->attack + attacker->kills * 2 - defense;
    if (damage < 1) {
        damage = 1;
    }
    target->hull -= damage;
    int destroyed = 0;
    if (target->hull <= 0) {
        target->hull = 0;
        target->alive = 0;
        attacker->kills += 1;
        destroyed = 1;
    }
    return success("OK ENGAGE " + to_string(attacker_id) + " " +
                   to_string(target_id) + " " + to_string(damage) + " " +
                   to_string(destroyed));
}
