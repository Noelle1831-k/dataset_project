#include "app.h"

static long long compute_damage(const Fighter *attacker, const Fighter *target,
                                const char *weapon, long long *energy_cost) {
    long long mult = 0;
    long long cost = 0;
    long long unlock_cost = 0;
    weapon_lookup(weapon, &mult, &cost, &unlock_cost);
    long long dmg = (attacker->atk * mult) / 10000 - target->defense;
    if (dmg < 1) {
        dmg = 1;
    }
    *energy_cost = cost;
    return dmg;
}

static void apply_hit(Fighter *attacker, Fighter *target, long long dmg,
                      long long *applied_out, long long *gain_out, int *killed_out) {
    long long before = target->hp;
    target->hp = before - dmg;
    if (target->hp < 0) {
        target->hp = 0;
    }
    long long applied = before - target->hp;
    long long gain = applied * 10;
    int killed = 0;
    if (target->hp == 0 && target->alive) {
        target->alive = 0;
        attacker->kills += 1;
        gain += 500;
        killed = 1;
    }
    attacker->score += gain;
    *applied_out = applied;
    *gain_out = gain;
    *killed_out = killed;
}

void cmd_init(World *world, long long seed, long long count, char *out) {
    if (!in_range(seed, 0, 1000000000) || !in_range(count, 1, 64)) {
        snprintf(out, OUT_SIZE, "ERR RANGE");
        return;
    }
    long long state = seed;
    world_reset(world);
    Fighter player = fighter_make("p1", 120, 18, 4);
    world_add(world, &player);
    for (long long index = 1; index <= count; index += 1) {
        state = (state * 1103 + 12345) % 1000003;
        long long hp = 40 + state % 41;
        state = (state * 1103 + 12345) % 1000003;
        long long atk = 8 + state % 10;
        state = (state * 1103 + 12345) % 1000003;
        long long defense = state % 5;
        char fid[MAX_TOKEN];
        snprintf(fid, sizeof(fid), "e%lld", index);
        Fighter enemy = fighter_make(fid, hp, atk, defense);
        world_add(world, &enemy);
    }
    snprintf(out, OUT_SIZE, "OK INIT %lld", count);
}

void cmd_add(World *world, const char *fid, long long hp, long long atk,
             long long defense, char *out) {
    if (!valid_id(fid)) {
        snprintf(out, OUT_SIZE, "ERR ID");
        return;
    }
    if (!in_range(hp, 1, 100000) || !in_range(atk, 1, 100000)) {
        snprintf(out, OUT_SIZE, "ERR RANGE");
        return;
    }
    if (!in_range(defense, 0, 100000)) {
        snprintf(out, OUT_SIZE, "ERR RANGE");
        return;
    }
    if (world_find(world, fid) != NULL) {
        snprintf(out, OUT_SIZE, "ERR ID");
        return;
    }
    if (world->count >= MAX_FIGHTERS) {
        snprintf(out, OUT_SIZE, "ERR FULL");
        return;
    }
    history_push(world);
    Fighter fighter = fighter_make(fid, hp, atk, defense);
    world_add(world, &fighter);
    snprintf(out, OUT_SIZE, "OK ADD %s", fid);
}

void cmd_act(World *world, const char *attacker_id, const char *target_id,
             const char *weapon, char *out) {
    Fighter *attacker = NULL;
    Fighter *target = NULL;
    if (!weapon_lookup(weapon, NULL, NULL, NULL)) {
        snprintf(out, OUT_SIZE, "ERR WEAPON");
        return;
    }
    attacker = world_find(world, attacker_id);
    target = world_find(world, target_id);
    if (attacker == NULL || target == NULL) {
        snprintf(out, OUT_SIZE, "ERR ID");
        return;
    }
    if (strcmp(attacker_id, target_id) == 0) {
        snprintf(out, OUT_SIZE, "ERR SAME");
        return;
    }
    if (!attacker->alive || !target->alive) {
        snprintf(out, OUT_SIZE, "ERR DEAD");
        return;
    }
    long long energy_cost = 0;
    long long dmg = compute_damage(attacker, target, weapon, &energy_cost);
    if (attacker->energy < energy_cost) {
        snprintf(out, OUT_SIZE, "ERR ENERGY");
        return;
    }
    history_push(world);
    attacker->energy -= energy_cost;
    long long applied = 0;
    long long gain = 0;
    int killed = 0;
    apply_hit(attacker, target, dmg, &applied, &gain, &killed);
    if (killed && strcmp(attacker->fid, "p1") == 0) {
        world->points += 12;
    }
    snprintf(out, OUT_SIZE, "OK ACT %lld %lld %lld", applied, target->hp, gain);
}

void cmd_step(World *world, long long ticks, char *out) {
    if (!in_range(ticks, 1, 200)) {
        snprintf(out, OUT_SIZE, "ERR RANGE");
        return;
    }
    history_push(world);
    Fighter *player = world_find(world, "p1");
    for (long long tick = 0; tick < ticks; tick += 1) {
        for (int i = 0; i < world->count; i += 1) {
            Fighter *fighter = &world->fighters[i];
            if (fighter->alive) {
                fighter->energy += 15;
                if (fighter->energy > 100) {
                    fighter->energy = 100;
                }
            }
        }
        if (player == NULL || !player->alive) {
            continue;
        }
        for (int i = 0; i < world->count; i += 1) {
            Fighter *fighter = &world->fighters[i];
            if (strcmp(fighter->fid, "p1") == 0 || !fighter->alive) {
                continue;
            }
            if (fighter->energy < 10) {
                continue;
            }
            fighter->energy -= 10;
            long long dmg = fighter->atk - player->defense;
            if (dmg < 1) {
                dmg = 1;
            }
            long long applied = 0;
            long long gain = 0;
            int killed = 0;
            apply_hit(fighter, player, dmg, &applied, &gain, &killed);
            if (killed) {
                break;
            }
        }
    }
    long long hp = player == NULL ? 0 : player->hp;
    snprintf(out, OUT_SIZE, "OK STEP %lld %lld", ticks, hp);
}

void cmd_unlock(World *world, const char *weapon, char *out) {
    long long cost = 0;
    if (!weapon_lookup(weapon, NULL, NULL, &cost)) {
        snprintf(out, OUT_SIZE, "ERR WEAPON");
        return;
    }
    if (world_owns(world, weapon)) {
        snprintf(out, OUT_SIZE, "ERR OWNED");
        return;
    }
    if (world->points < cost) {
        snprintf(out, OUT_SIZE, "ERR POINTS");
        return;
    }
    history_push(world);
    world->points -= cost;
    world_unlock(world, weapon);
    snprintf(out, OUT_SIZE, "OK UNLOCK %s %lld", weapon, world->points);
}
