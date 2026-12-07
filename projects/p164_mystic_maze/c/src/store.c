#include "app.h"

void init_state(GameState *state) {
    state->inited = false;
    state->n = 0;
    state->hero_count = 0;
    state->loot_total = 0;
    state->moves = 0;
    for (int i = 0; i < MAX_CHAMBERS; ++i) {
        state->chambers[i].danger = 0;
        state->chambers[i].loot = 0;
        state->chambers[i].item = 0;
        state->chambers[i].cleared = 0;
    }
    for (int i = 0; i < MAX_HEROES; ++i) {
        state->heroes[i].id = 0;
        state->heroes[i].hp = 0;
        state->heroes[i].bag[0] = 0;
        state->heroes[i].bag[1] = 0;
        state->heroes[i].bag[2] = 0;
    }
}

Hero *find_hero(GameState *state, int hero_id) {
    for (int i = 0; i < state->hero_count; ++i) {
        if (state->heroes[i].id == hero_id) {
            return &state->heroes[i];
        }
    }
    return NULL;
}

bool add_hero(GameState *state, int hero_id, int atk, int def, int hp) {
    if (hero_id < 1 || hero_id > MAX_HEROES) {
        return false;
    }
    if (find_hero(state, hero_id) != NULL) {
        return false;
    }
    if (state->hero_count >= MAX_HEROES) {
        return false;
    }
    Hero *hero = &state->heroes[state->hero_count];
    hero->id = hero_id;
    hero->atk = atk;
    hero->def = def;
    hero->hp = hp;
    hero->maxhp = hp;
    hero->pos = 1;
    hero->score = 0;
    hero->alive = 1;
    hero->bag[0] = 0;
    hero->bag[1] = 0;
    hero->bag[2] = 0;
    state->hero_count += 1;
    return true;
}

bool init_maze(GameState *state, int n) {
    if (n < 1 || n > MAX_CHAMBERS) {
        return false;
    }
    state->n = n;
    for (int i = 1; i <= n; ++i) {
        int idx = i - 1;
        state->chambers[idx].danger = ((i * i) % 9) + 1;
        state->chambers[idx].loot = ((i * 3) % 7) + 1;
        state->chambers[idx].item = i % 3;
        state->chambers[idx].cleared = 0;
    }
    state->hero_count = 0;
    state->loot_total = 0;
    state->moves = 0;
    state->inited = true;
    add_hero(state, 1, 5, 3, 40);
    return true;
}

int clamp_position(const GameState *state, int pos) {
    if (pos < 1) {
        return 1;
    }
    if (pos > state->n) {
        return state->n;
    }
    return pos;
}

int count_cleared(const GameState *state) {
    int total = 0;
    for (int i = 0; i < state->n; ++i) {
        if (state->chambers[i].cleared) {
            total += 1;
        }
    }
    return total;
}

int living_hp(const GameState *state) {
    int total = 0;
    for (int i = 0; i < state->hero_count; ++i) {
        if (state->heroes[i].alive) {
            total += state->heroes[i].hp;
        }
    }
    return total;
}
