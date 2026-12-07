#include "app.h"

static const int VETERAN_KILLS = 3;
static const int VETERAN_BONUS = 10;
static const int MAX_HP = 1000;
static const int MAX_ATK = 500;
static const int MAX_TICKS = 1000;

int damage_of(const Unit *unit) {
    if (unit->kills >= VETERAN_KILLS) {
        return unit->atk + VETERAN_BONUS;
    }
    return unit->atk;
}

Unit *pick_target(Arena *arena, const Unit *attacker) {
    Unit *best = NULL;
    for (int i = 0; i < arena->count; i += 1) {
        Unit *unit = &arena->units[i];
        if (!is_alive(unit)) {
            continue;
        }
        if (unit->team == attacker->team) {
            continue;
        }
        if (best == NULL) {
            best = unit;
        } else if (unit->hp < best->hp) {
            best = unit;
        } else if (unit->hp == best->hp && strcmp(unit->uid, best->uid) < 0) {
            best = unit;
        }
    }
    return best;
}

int apply_attack(Arena *arena, Unit *attacker, Unit *target) {
    int applied = damage_of(attacker);
    if (applied > target->hp) {
        applied = target->hp;
    }
    target->hp = target->hp - applied;
    arena->damage_total += applied;
    if (target->hp <= 0) {
        target->hp = 0;
        target->alive = false;
        attacker->kills += 1;
    }
    return applied;
}

static int compare_uid(const void *left, const void *right) {
    const Unit *a = *(const Unit **)left;
    const Unit *b = *(const Unit **)right;
    return strcmp(a->uid, b->uid);
}

void cmd_add(Arena *arena, History *history, const Tokens *tokens) {
    if (!arena->initialized) {
        printf("ERR NO_STATE\n");
        return;
    }
    if (tokens->count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *uid = tokens->text[1];
    if (!valid_id(uid)) {
        printf("ERR ARG\n");
        return;
    }
    char team = parse_team(tokens->text[2]);
    if (team == 0) {
        printf("ERR ARG\n");
        return;
    }
    int hp = 0;
    if (!parse_ranged(tokens->text[3], 1, MAX_HP, &hp)) {
        printf("ERR ARG\n");
        return;
    }
    int atk = 0;
    if (!parse_ranged(tokens->text[4], 1, MAX_ATK, &atk)) {
        printf("ERR ARG\n");
        return;
    }
    if (find_unit(arena, uid) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (arena->count >= arena->capacity) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_record(history, arena);
    Unit unit;
    memset(&unit, 0, sizeof(Unit));
    strncpy(unit.uid, uid, sizeof(unit.uid) - 1);
    unit.team = team;
    unit.hp = hp;
    unit.max_hp = hp;
    unit.atk = atk;
    unit.kills = 0;
    unit.alive = true;
    insert_unit(arena, &unit);
    printf("OK ADD %s %c %d %d\n", uid, team, hp, atk);
}

void cmd_act(Arena *arena, History *history, const Tokens *tokens) {
    if (!arena->initialized) {
        printf("ERR NO_STATE\n");
        return;
    }
    if (tokens->count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    Unit *attacker = find_unit(arena, tokens->text[1]);
    if (attacker == NULL || !valid_id(tokens->text[1])) {
        printf("ERR NO_UNIT\n");
        return;
    }
    if (!valid_id(tokens->text[2])) {
        printf("ERR NO_TARGET\n");
        return;
    }
    if (strcmp(tokens->text[1], tokens->text[2]) == 0) {
        printf("ERR SELF_TARGET\n");
        return;
    }
    Unit *target = find_unit(arena, tokens->text[2]);
    if (target == NULL || !is_alive(target)) {
        printf("ERR NO_TARGET\n");
        return;
    }
    if (!is_alive(attacker)) {
        printf("ERR DEAD_ATTACKER\n");
        return;
    }
    if (attacker->team == target->team) {
        printf("ERR FRIENDLY_FIRE\n");
        return;
    }
    history_record(history, arena);
    int applied = apply_attack(arena, attacker, target);
    printf("OK ACT %s %s %d %d %d\n", attacker->uid, target->uid, applied,
           target->hp, attacker->kills);
}

void cmd_step(Arena *arena, History *history, const Tokens *tokens) {
    if (!arena->initialized) {
        printf("ERR NO_STATE\n");
        return;
    }
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int ticks = 0;
    if (!parse_ranged(tokens->text[1], 1, MAX_TICKS, &ticks)) {
        printf("ERR ARG\n");
        return;
    }
    history_record(history, arena);
    int ran = 0;
    int eliminated = 0;
    for (int tick = 0; tick < ticks; tick += 1) {
        Unit *attackers[MAX_UNITS];
        int count = 0;
        for (int i = 0; i < arena->count; i += 1) {
            if (is_alive(&arena->units[i])) {
                attackers[count] = &arena->units[i];
                count += 1;
            }
        }
        qsort(attackers, (size_t)count, sizeof(Unit *), compare_uid);
        if (count == 0) {
            break;
        }
        if (pick_target(arena, attackers[0]) == NULL) {
            break;
        }
        ran += 1;
        for (int i = 0; i < count; i += 1) {
            Unit *attacker = attackers[i];
            if (!is_alive(attacker)) {
                continue;
            }
            Unit *target = pick_target(arena, attacker);
            if (target == NULL) {
                break;
            }
            int before_hp = target->hp;
            apply_attack(arena, attacker, target);
            if (target->hp == 0 && before_hp > 0) {
                eliminated += 1;
            }
        }
    }
    printf("OK STEP %d %d %d\n", ticks, ran, eliminated);
}
