#include "app.h"

int character_power(const Character *unit) {
    return unit->hp * 2 + unit->atk * 3 + unit->def * 2 + unit->spd * 4;
}

void battle_init(Battle *battle) {
    battle->count = 0;
    battle->turn = 0;
}

int battle_find(const Battle *battle, const char *id) {
    int index = 0;
    while (index < battle->count) {
        if (strcmp(battle->chars[index].id, id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int battle_add(Battle *battle, const Character *unit) {
    if (battle->count >= MAX_CHARS) {
        return 0;
    }
    battle->chars[battle->count] = *unit;
    battle->count += 1;
    return 1;
}

void battle_remove(Battle *battle, int index) {
    int cursor = index;
    while (cursor + 1 < battle->count) {
        battle->chars[cursor] = battle->chars[cursor + 1];
        cursor += 1;
    }
    battle->count -= 1;
}

int battle_living(const Battle *battle, char team) {
    int living = 0;
    int index = 0;
    while (index < battle->count) {
        const Character *unit = &battle->chars[index];
        if (unit->hp > 0 && (team == '\0' || unit->team == team)) {
            living += 1;
        }
        index += 1;
    }
    return living;
}

void battle_clone(Battle *dest, const Battle *source) {
    *dest = *source;
}

void battle_restore(Battle *battle, const Battle *snapshot) {
    *battle = *snapshot;
}
