#include "app.h"

static OpResult make_result(int ok, const char *message) {
    OpResult result;
    result.ok = ok;
    snprintf(result.message, MESSAGE_SIZE, "%s", message);
    return result;
}

OpResult op_deploy(GameState *state, History *history, char *args[], int argc) {
    if (argc != 5) {
        return make_result(0, "ERR BAD_ARG");
    }
    int ship_id = 0;
    int planet = 0;
    int attack = 0;
    int hull = 0;
    int fuel = 0;
    if (!parser_parse_bounded(args[0], 1, 999999, &ship_id)) {
        return make_result(0, "ERR BAD_ARG");
    }
    if (!parser_parse_bounded(args[1], 1, state->planet_count, &planet)) {
        return make_result(0, "ERR BAD_ARG");
    }
    if (!parser_parse_bounded(args[2], 1, 999, &attack)) {
        return make_result(0, "ERR BAD_ARG");
    }
    if (!parser_parse_bounded(args[3], 1, 999, &hull)) {
        return make_result(0, "ERR BAD_ARG");
    }
    if (!parser_parse_bounded(args[4], 0, 999, &fuel)) {
        return make_result(0, "ERR BAD_ARG");
    }
    if (store_find(state, ship_id) != NULL) {
        return make_result(0, "ERR DUP_SHIP");
    }
    if (state->ship_count >= store_capacity(state)) {
        return make_result(0, "ERR CAPACITY");
    }
    history_record(history, state);
    Ship ship = {ship_id, planet, attack, hull, fuel, 0, 1};
    store_add_ship(state, &ship);
    OpResult result;
    result.ok = 1;
    snprintf(result.message, MESSAGE_SIZE, "OK DEPLOY %d %d", ship_id, planet);
    return result;
}

OpResult op_move(GameState *state, History *history, char *args[], int argc) {
    if (argc != 2) {
        return make_result(0, "ERR BAD_ARG");
    }
    int ship_id = 0;
    int dest = 0;
    if (!parser_parse_int(args[0], &ship_id) ||
        !parser_parse_int(args[1], &dest)) {
        return make_result(0, "ERR BAD_ARG");
    }
    Ship *ship = store_find(state, ship_id);
    if (ship == NULL) {
        return make_result(0, "ERR UNKNOWN_SHIP");
    }
    if (dest < 1 || dest > state->planet_count) {
        return make_result(0, "ERR PLANET");
    }
    if (ship->alive != 1) {
        return make_result(0, "ERR DEAD");
    }
    if (ship->planet == dest) {
        return make_result(0, "ERR SAME_PLANET");
    }
    int direct = ship->planet - dest;
    if (direct < 0) {
        direct = -direct;
    }
    int hops = direct;
    int wrapped = state->planet_count - direct;
    if (wrapped < hops) {
        hops = wrapped;
    }
    int cost = hops * 2 + 1;
    if (ship->fuel < cost) {
        return make_result(0, "ERR FUEL");
    }
    history_record(history, state);
    ship->fuel -= cost;
    ship->planet = dest;
    OpResult result;
    result.ok = 1;
    snprintf(result.message, MESSAGE_SIZE, "OK MOVE %d %d %d",
             ship_id, dest, cost);
    return result;
}

OpResult op_engage(GameState *state, History *history, char *args[], int argc) {
    if (argc != 2) {
        return make_result(0, "ERR BAD_ARG");
    }
    int attacker_id = 0;
    int target_id = 0;
    if (!parser_parse_int(args[0], &attacker_id) ||
        !parser_parse_int(args[1], &target_id)) {
        return make_result(0, "ERR BAD_ARG");
    }
    Ship *attacker = store_find(state, attacker_id);
    Ship *target = store_find(state, target_id);
    if (attacker == NULL || target == NULL) {
        return make_result(0, "ERR UNKNOWN_SHIP");
    }
    if (attacker_id == target_id) {
        return make_result(0, "ERR SELF");
    }
    if (attacker->alive != 1 || target->alive != 1) {
        return make_result(0, "ERR DEAD");
    }
    if (attacker->planet != target->planet) {
        return make_result(0, "ERR RANGE");
    }
    history_record(history, state);
    int defense = store_planet_value(target->planet, state->planet_count) / 2;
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
    OpResult result;
    result.ok = 1;
    snprintf(result.message, MESSAGE_SIZE, "OK ENGAGE %d %d %d %d",
             attacker_id, target_id, damage, destroyed);
    return result;
}
