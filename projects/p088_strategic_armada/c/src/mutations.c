#include "app.h"

void cmd_init(Armada *state, Args *args) {
    if (args->argc != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long credits = 0;
    long long fuel = 0;
    if (!parse_bounded(args->argv[0], 0, MAX_CREDITS, &credits)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!parse_bounded(args->argv[1], 0, MAX_FUEL, &fuel)) {
        printf("ERR RANGE\n");
        return;
    }
    reset_armada(state, credits, fuel);
    printf("OK INIT ships=0 credits=%lld fuel=%lld\n", state->credits, state->fuel);
}

void cmd_build(Armada *state, Args *args) {
    if (args->argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(args->argv[0])) {
        printf("ERR ARGS\n");
        return;
    }
    char cls[12];
    if (!parse_class(args->argv[1], cls, sizeof(cls))) {
        printf("ERR CLASS\n");
        return;
    }
    const ClassSpec *spec = class_spec(cls);
    if (spec == NULL) {
        printf("ERR CLASS\n");
        return;
    }
    int sector = 0;
    if (!parse_sector(args->argv[2], &sector) || sector < 0) {
        printf("ERR RANGE\n");
        return;
    }
    if (find_ship(state, args->argv[0]) != NULL) {
        printf("ERR DUPLICATE\n");
        return;
    }
    if (spec->cost > state->credits) {
        printf("ERR CREDITS\n");
        return;
    }
    record_history(state, "BUILD");
    state->credits -= spec->cost;
    Ship ship;
    memset(&ship, 0, sizeof(ship));
    snprintf(ship.sid, sizeof(ship.sid), "%s", args->argv[0]);
    snprintf(ship.cls, sizeof(ship.cls), "%s", cls);
    ship.power = spec->power;
    ship.hull = spec->hull;
    ship.sector = sector;
    ship.upgrades = 0;
    add_ship(state, &ship);
    printf("OK BUILD %s %s power=%lld hull=%lld sector=%d credits=%lld\n",
           ship.sid, ship.cls, ship.power, ship.hull, ship.sector, state->credits);
}

void cmd_upgrade(Armada *state, Args *args) {
    if (args->argc != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(args->argv[0])) {
        printf("ERR ARGS\n");
        return;
    }
    long long points = 0;
    if (!parse_bounded(args->argv[1], 1, 10, &points)) {
        printf("ERR RANGE\n");
        return;
    }
    Ship *ship = find_ship(state, args->argv[0]);
    if (ship == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    long long next_power = ship->power + points * 3;
    if (next_power > POWER_CAP) {
        printf("ERR CAP\n");
        return;
    }
    long long cost = points * 40;
    if (cost > state->credits) {
        printf("ERR CREDITS\n");
        return;
    }
    record_history(state, "UPGRADE");
    state->credits -= cost;
    ship->power = next_power;
    ship->hull += points * 2;
    ship->upgrades += (int)points;
    printf("OK UPGRADE %s power=%lld hull=%lld credits=%lld\n",
           ship->sid, ship->power, ship->hull, state->credits);
}

void cmd_move(Armada *state, Args *args) {
    if (args->argc != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(args->argv[0])) {
        printf("ERR ARGS\n");
        return;
    }
    int sector = 0;
    if (!parse_sector(args->argv[1], &sector) || sector < 0) {
        printf("ERR RANGE\n");
        return;
    }
    Ship *ship = find_ship(state, args->argv[0]);
    if (ship == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    int distance = ship->sector - sector;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance == 0) {
        printf("ERR SAME\n");
        return;
    }
    const ClassSpec *spec = class_spec(ship->cls);
    long long cost = (long long)distance * spec->fuel;
    if (cost > state->fuel) {
        printf("ERR FUEL\n");
        return;
    }
    record_history(state, "MOVE");
    state->fuel -= cost;
    ship->sector = sector;
    printf("OK MOVE %s sector=%d fuel=%lld\n", ship->sid, ship->sector, state->fuel);
}

void cmd_engage(Armada *state, Args *args) {
    if (args->argc != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(args->argv[0]) || !valid_id(args->argv[1])) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(args->argv[0], args->argv[1]) == 0) {
        printf("ERR SELF\n");
        return;
    }
    Ship *attacker = find_ship(state, args->argv[0]);
    Ship *defender = find_ship(state, args->argv[1]);
    if (attacker == NULL || defender == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    if (attacker->sector != defender->sector) {
        printf("ERR SECTOR\n");
        return;
    }
    char attacker_id[SID_MAX_LEN + 1];
    char defender_id[SID_MAX_LEN + 1];
    snprintf(attacker_id, sizeof(attacker_id), "%s", attacker->sid);
    snprintf(defender_id, sizeof(defender_id), "%s", defender->sid);
    record_history(state, "ENGAGE");
    long long damage = (attacker->power + (long long)attacker->upgrades * 3) / 2 + 1;
    long long counter = (defender->power + (long long)defender->upgrades * 2) / 2 + 1;
    attacker->hull -= counter;
    defender->hull -= damage;
    bool defender_down = defender->hull <= 0;
    bool attacker_down = attacker->hull <= 0;
    long long bounty = 0;
    if (defender_down) {
        bounty = defender->power * 2;
        state->destroyed += 1;
    }
    if (attacker_down) {
        state->destroyed += 1;
    }
    if (defender_down) {
        remove_ship(state, defender_id);
    }
    if (attacker_down) {
        remove_ship(state, attacker_id);
    }
    state->credits += bounty;
    const char *status = "HIT";
    if (defender_down && attacker_down) {
        status = "MUTUAL";
    } else if (defender_down) {
        status = "WIN";
    } else if (attacker_down) {
        status = "LOSS";
    }
    printf("OK ENGAGE dmg=%lld counter=%lld status=%s\n", damage, counter, status);
}
