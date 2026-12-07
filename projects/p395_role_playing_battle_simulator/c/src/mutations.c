#include "app.h"

static int compare_actors(const void *left, const void *right) {
    Character *const *first = (Character *const *)left;
    Character *const *second = (Character *const *)right;
    if ((*first)->spd != (*second)->spd) {
        return (*first)->spd > (*second)->spd ? -1 : 1;
    }
    return strcmp((*first)->id, (*second)->id);
}

static int target_before(const Character *candidate, const Character *best) {
    if (candidate->spd != best->spd) {
        return candidate->spd > best->spd;
    }
    if (candidate->hp != best->hp) {
        return candidate->hp < best->hp;
    }
    return strcmp(candidate->id, best->id) < 0;
}

const char *add_character(Battle *battle, History *history,
                          char **tokens, int count, char *out, size_t cap) {
    AddArgs parsed;
    const char *error = parse_add_args(tokens, count, &parsed);
    if (error != NULL) {
        return error;
    }
    if (battle_find(battle, parsed.id) >= 0) {
        return "ERR_DUP_ID";
    }
    if (battle->count >= MAX_CHARS) {
        return "ERR_FULL";
    }
    history_record(history, battle, "ADD");
    Character unit;
    strcpy(unit.id, parsed.id);
    unit.team = parsed.team;
    unit.hp = parsed.hp;
    unit.atk = parsed.atk;
    unit.def = parsed.def;
    unit.spd = parsed.spd;
    battle_add(battle, &unit);
    snprintf(out, cap, "OK ADD %s", parsed.id);
    return NULL;
}

const char *update_character(Battle *battle, History *history,
                             char **tokens, int count, char *out, size_t cap) {
    UpdateArgs parsed;
    const char *error = parse_update_args(tokens, count, &parsed);
    if (error != NULL) {
        return error;
    }
    int index = battle_find(battle, parsed.id);
    if (index < 0) {
        return "ERR_NOT_FOUND";
    }
    history_record(history, battle, "UPDATE");
    Character *unit = &battle->chars[index];
    if (parsed.is_team) {
        unit->team = parsed.team;
        snprintf(out, cap, "OK UPDATE %s %s %c",
                 parsed.id, parsed.field, parsed.team);
    } else if (strcmp(parsed.field, "hp") == 0) {
        unit->hp = parsed.number;
    } else if (strcmp(parsed.field, "atk") == 0) {
        unit->atk = parsed.number;
    } else if (strcmp(parsed.field, "def") == 0) {
        unit->def = parsed.number;
    } else {
        unit->spd = parsed.number;
    }
    if (!parsed.is_team) {
        snprintf(out, cap, "OK UPDATE %s %s %d",
                 parsed.id, parsed.field, parsed.number);
    }
    return NULL;
}

const char *delete_character(Battle *battle, History *history,
                             char **tokens, int count, char *out, size_t cap) {
    if (count != 1) {
        return "ERR_ARG_COUNT";
    }
    if (!valid_id(tokens[0])) {
        return "ERR_ID";
    }
    int index = battle_find(battle, tokens[0]);
    if (index < 0) {
        return "ERR_NOT_FOUND";
    }
    history_record(history, battle, "DELETE");
    battle_remove(battle, index);
    snprintf(out, cap, "OK DELETE %s", tokens[0]);
    return NULL;
}

const char *step_battle(Battle *battle, History *history,
                        char **tokens, int count, char *out, size_t cap) {
    (void)tokens;
    if (count != 0) {
        return "ERR_ARG_COUNT";
    }
    if (battle_living(battle, 'A') == 0 || battle_living(battle, 'B') == 0) {
        return "ERR_BATTLE";
    }
    history_record(history, battle, "STEP");
    Character *actors[MAX_CHARS];
    int actor_count = 0;
    int index = 0;
    while (index < battle->count) {
        if (battle->chars[index].hp > 0) {
            actors[actor_count] = &battle->chars[index];
            actor_count += 1;
        }
        index += 1;
    }
    qsort(actors, (size_t)actor_count, sizeof(Character *), compare_actors);
    int hits = 0;
    int knockouts = 0;
    int cursor = 0;
    while (cursor < actor_count) {
        Character *actor = actors[cursor];
        cursor += 1;
        if (actor->hp <= 0) {
            continue;
        }
        Character *target = NULL;
        int scan = 0;
        while (scan < battle->count) {
            Character *unit = &battle->chars[scan];
            scan += 1;
            if (unit->hp <= 0 || unit->team == actor->team) {
                continue;
            }
            if (target == NULL || target_before(unit, target)) {
                target = unit;
            }
        }
        if (target == NULL) {
            break;
        }
        int damage = actor->atk - target->def / 2;
        if (damage < 1) {
            damage = 1;
        }
        target->hp -= damage;
        if (target->hp < 0) {
            target->hp = 0;
        }
        hits += 1;
        if (target->hp == 0) {
            knockouts += 1;
        }
    }
    battle->turn += 1;
    snprintf(out, cap, "OK STEP %d %d %d", battle->turn, hits, knockouts);
    return NULL;
}
