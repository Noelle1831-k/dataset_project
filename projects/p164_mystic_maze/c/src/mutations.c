#include "app.h"

void cmd_init(GameState *state, const Command *cmd) {
    if (!arity_ok(cmd, 1)) {
        printf("ERR SYNTAX\n");
        return;
    }
    int size = 0;
    if (!parse_integer(arg_at(cmd, 0), &size)) {
        printf("ERR INT\n");
        return;
    }
    if (size < 1 || size > MAX_CHAMBERS) {
        printf("ERR RANGE\n");
        return;
    }
    if (state->inited) {
        printf("ERR STATE\n");
        return;
    }
    init_maze(state, size);
    printf("INIT %d hero=1\n", size);
}

void cmd_spawn(GameState *state, History *hist, const Command *cmd) {
    if (!arity_ok(cmd, 4)) {
        printf("ERR SYNTAX\n");
        return;
    }
    int hero_id = 0;
    int atk = 0;
    int def = 0;
    int hp = 0;
    if (!parse_integer(arg_at(cmd, 0), &hero_id) ||
        !parse_integer(arg_at(cmd, 1), &atk) ||
        !parse_integer(arg_at(cmd, 2), &def) ||
        !parse_integer(arg_at(cmd, 3), &hp)) {
        printf("ERR INT\n");
        return;
    }
    if (hero_id < 1 || hero_id > MAX_HEROES) {
        printf("ERR RANGE\n");
        return;
    }
    if (atk < 1 || atk > 50 || def < 0 || def > 50 || hp < 1 || hp > 200) {
        printf("ERR RANGE\n");
        return;
    }
    if (find_hero(state, hero_id) != NULL) {
        printf("ERR HERO_EXISTS\n");
        return;
    }
    push_history(hist, state);
    add_hero(state, hero_id, atk, def, hp);
    printf("SPAWN %d hp=%d\n", hero_id, hp);
}

void cmd_move(GameState *state, History *hist, const Command *cmd) {
    if (!arity_ok(cmd, 2)) {
        printf("ERR SYNTAX\n");
        return;
    }
    int hero_id = 0;
    int delta = 0;
    if (!parse_integer(arg_at(cmd, 0), &hero_id) ||
        !parse_integer(arg_at(cmd, 1), &delta)) {
        printf("ERR INT\n");
        return;
    }
    if (delta == 0 || delta < -63 || delta > 63) {
        printf("ERR RANGE\n");
        return;
    }
    Hero *hero = find_hero(state, hero_id);
    if (hero == NULL) {
        printf("ERR NO_HERO\n");
        return;
    }
    if (!hero->alive) {
        printf("ERR DEAD\n");
        return;
    }
    push_history(hist, state);
    int direction = delta > 0 ? 1 : -1;
    int steps = delta > 0 ? delta : -delta;
    int walked = 0;
    while (walked < steps) {
        int nxt = clamp_position(state, hero->pos + direction);
        if (nxt == hero->pos) {
            break;
        }
        hero->pos = nxt;
        state->moves += 1;
        walked += 1;
        if (state->chambers[nxt - 1].cleared) {
            continue;
        }
        int dmg = trap_damage(state, nxt, hero->def);
        hero->hp -= dmg;
        if (hero->hp <= 0) {
            hero->hp = 0;
            hero->alive = 0;
            break;
        }
    }
    printf("MOVE %d %d hp=%d alive=%d\n", hero_id, hero->pos, hero->hp, hero->alive);
}

void cmd_fight(GameState *state, History *hist, const Command *cmd) {
    if (!arity_ok(cmd, 1)) {
        printf("ERR SYNTAX\n");
        return;
    }
    int hero_id = 0;
    if (!parse_integer(arg_at(cmd, 0), &hero_id)) {
        printf("ERR INT\n");
        return;
    }
    Hero *hero = find_hero(state, hero_id);
    if (hero == NULL) {
        printf("ERR NO_HERO\n");
        return;
    }
    if (!hero->alive) {
        printf("ERR DEAD\n");
        return;
    }
    int idx = chamber_at(state, hero->pos);
    if (idx < 0) {
        printf("ERR RANGE\n");
        return;
    }
    if (state->chambers[idx].cleared) {
        printf("ERR ALREADY_CLEARED\n");
        return;
    }
    push_history(hist, state);
    int danger = state->chambers[idx].danger;
    int loot = state->chambers[idx].loot;
    int hit = hero->atk - danger / 2;
    if (hit < 1) {
        hit = 1;
    }
    int rounds = (danger * 2 + hit - 1) / hit;
    int per_round = (danger + 1) / 2 - hero->def / 4;
    if (per_round < 1) {
        per_round = 1;
    }
    int taken = (rounds - 1) * per_round;
    if (taken >= hero->hp) {
        hero->hp = 0;
        hero->alive = 0;
        printf("FIGHT %d dead=1 pos=%d rounds=%d\n", hero_id, hero->pos, rounds);
        return;
    }
    hero->hp -= taken;
    state->chambers[idx].cleared = 1;
    hero->score += loot * 10 + danger * 3;
    state->loot_total += loot;
    int item = state->chambers[idx].item;
    hero->bag[item] += 1;
    printf("FIGHT %d cleared=%d hp=%d score=%d item=%s rounds=%d\n",
           hero_id, hero->pos, hero->hp, hero->score, item_label(item), rounds);
}

void cmd_use(GameState *state, History *hist, const Command *cmd) {
    if (!arity_ok(cmd, 2)) {
        printf("ERR SYNTAX\n");
        return;
    }
    int hero_id = 0;
    if (!parse_integer(arg_at(cmd, 0), &hero_id)) {
        printf("ERR INT\n");
        return;
    }
    int slot = 0;
    if (!item_lookup(arg_at(cmd, 1), &slot)) {
        printf("ERR SYNTAX\n");
        return;
    }
    Hero *hero = find_hero(state, hero_id);
    if (hero == NULL) {
        printf("ERR NO_HERO\n");
        return;
    }
    if (!hero->alive) {
        printf("ERR DEAD\n");
        return;
    }
    if (hero->bag[slot] < 1) {
        printf("ERR NO_ITEM\n");
        return;
    }
    push_history(hist, state);
    hero->bag[slot] -= 1;
    if (slot == 0) {
        int healed = hero->hp + 20;
        hero->hp = healed < hero->maxhp ? healed : hero->maxhp;
    } else if (slot == 1) {
        int boosted = hero->atk + 2;
        hero->atk = boosted < 99 ? boosted : 99;
    } else {
        int guarded = hero->def + 2;
        hero->def = guarded < 50 ? guarded : 50;
    }
    printf("USE %d %s hp=%d atk=%d def=%d left=%d\n",
           hero_id, item_label(slot), hero->hp, hero->atk, hero->def, hero->bag[slot]);
}
