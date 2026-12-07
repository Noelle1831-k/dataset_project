#include "app.h"

void mutation_init(State *state) {
    store_init(state);
}

const char *mutation_recruit(State *state, int uid, int role, int power, int armor, int hp,
                             Unit *created) {
    if (store_find(state, uid) != NULL) {
        return "DUPLICATE";
    }
    Unit unit;
    unit.uid = uid;
    unit.role = role;
    unit.power = power;
    unit.armor = armor;
    unit.hp = hp;
    unit.deployed = 0;
    if (!store_add(state, &unit)) {
        return "CAPACITY";
    }
    *created = unit;
    return NULL;
}

const char *mutation_dismiss(State *state, int uid, Unit *snapshot) {
    Unit *unit = store_find(state, uid);
    if (unit == NULL) {
        return "NO_UNIT";
    }
    *snapshot = *unit;
    Unit removed;
    store_remove(state, uid, &removed);
    return NULL;
}

const char *mutation_deploy(State *state, int uid, int *active) {
    Unit *unit = store_find(state, uid);
    if (unit == NULL) {
        return "NO_UNIT";
    }
    if (unit->deployed) {
        return "ALREADY_DEPLOYED";
    }
    if (store_deployed_count(state) >= SQUAD_CAP) {
        return "SQUAD_FULL";
    }
    unit->deployed = 1;
    *active = store_deployed_count(state);
    return NULL;
}
