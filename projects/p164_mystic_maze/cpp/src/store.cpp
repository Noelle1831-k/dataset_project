#include "app.hpp"

void initState(GameState &state) {
    state.inited = false;
    state.n = 0;
    state.heroCount = 0;
    state.lootTotal = 0;
    state.moves = 0;
    for (int i = 0; i < MAX_CHAMBERS; ++i) {
        state.chambers[i].danger = 0;
        state.chambers[i].loot = 0;
        state.chambers[i].item = 0;
        state.chambers[i].cleared = 0;
    }
    for (int i = 0; i < MAX_HEROES; ++i) {
        state.heroes[i].id = 0;
        state.heroes[i].hp = 0;
        state.heroes[i].bag[0] = 0;
        state.heroes[i].bag[1] = 0;
        state.heroes[i].bag[2] = 0;
    }
}

Hero *findHero(GameState &state, int heroId) {
    for (int i = 0; i < state.heroCount; ++i) {
        if (state.heroes[i].id == heroId) {
            return &state.heroes[i];
        }
    }
    return NULL;
}

bool addHero(GameState &state, int heroId, int atk, int defense, int hp) {
    if (heroId < 1 || heroId > MAX_HEROES) {
        return false;
    }
    if (findHero(state, heroId) != NULL) {
        return false;
    }
    if (state.heroCount >= MAX_HEROES) {
        return false;
    }
    Hero *hero = &state.heroes[state.heroCount];
    hero->id = heroId;
    hero->atk = atk;
    hero->def = defense;
    hero->hp = hp;
    hero->maxhp = hp;
    hero->pos = 1;
    hero->score = 0;
    hero->alive = 1;
    hero->bag[0] = 0;
    hero->bag[1] = 0;
    hero->bag[2] = 0;
    state.heroCount += 1;
    return true;
}

bool initMaze(GameState &state, int n) {
    if (n < 1 || n > MAX_CHAMBERS) {
        return false;
    }
    state.n = n;
    for (int i = 1; i <= n; ++i) {
        Chamber *cell = &state.chambers[i - 1];
        cell->danger = ((i * i) % 9) + 1;
        cell->loot = ((i * 3) % 7) + 1;
        cell->item = i % 3;
        cell->cleared = 0;
    }
    state.heroCount = 0;
    state.lootTotal = 0;
    state.moves = 0;
    state.inited = true;
    addHero(state, 1, 5, 3, 40);
    return true;
}

int clampPosition(const GameState &state, int pos) {
    if (pos < 1) {
        return 1;
    }
    if (pos > state.n) {
        return state.n;
    }
    return pos;
}

int countCleared(const GameState &state) {
    int total = 0;
    for (int i = 0; i < state.n; ++i) {
        if (state.chambers[i].cleared) {
            total += 1;
        }
    }
    return total;
}

int livingHp(const GameState &state) {
    int total = 0;
    for (int i = 0; i < state.heroCount; ++i) {
        if (state.heroes[i].alive) {
            total += state.heroes[i].hp;
        }
    }
    return total;
}
