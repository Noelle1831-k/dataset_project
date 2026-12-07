#include "app.hpp"

vector<string> cmdInit(GameState &state, const vector<string> &args) {
    vector<string> out;
    if (!arityOk(args, 1)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int size = 0;
    if (!parseInteger(args[0], size)) {
        out.push_back("ERR INT");
        return out;
    }
    if (size < 1 || size > MAX_CHAMBERS) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (state.inited) {
        out.push_back("ERR STATE");
        return out;
    }
    initMaze(state, size);
    out.push_back("INIT " + to_string(size) + " hero=1");
    return out;
}

vector<string> cmdSpawn(GameState &state, History &hist, const vector<string> &args) {
    vector<string> out;
    if (!arityOk(args, 4)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int heroId = 0;
    int atk = 0;
    int defense = 0;
    int hp = 0;
    if (!parseInteger(args[0], heroId) || !parseInteger(args[1], atk) ||
        !parseInteger(args[2], defense) || !parseInteger(args[3], hp)) {
        out.push_back("ERR INT");
        return out;
    }
    if (heroId < 1 || heroId > MAX_HEROES) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (atk < 1 || atk > 50 || defense < 0 || defense > 50 || hp < 1 || hp > 200) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (findHero(state, heroId) != NULL) {
        out.push_back("ERR HERO_EXISTS");
        return out;
    }
    pushHistory(hist, state);
    addHero(state, heroId, atk, defense, hp);
    out.push_back("SPAWN " + to_string(heroId) + " hp=" + to_string(hp));
    return out;
}

vector<string> cmdMove(GameState &state, History &hist, const vector<string> &args) {
    vector<string> out;
    if (!arityOk(args, 2)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int heroId = 0;
    int delta = 0;
    if (!parseInteger(args[0], heroId) || !parseInteger(args[1], delta)) {
        out.push_back("ERR INT");
        return out;
    }
    if (delta == 0 || delta < -63 || delta > 63) {
        out.push_back("ERR RANGE");
        return out;
    }
    Hero *hero = findHero(state, heroId);
    if (hero == NULL) {
        out.push_back("ERR NO_HERO");
        return out;
    }
    if (!hero->alive) {
        out.push_back("ERR DEAD");
        return out;
    }
    pushHistory(hist, state);
    int direction = delta > 0 ? 1 : -1;
    int steps = delta > 0 ? delta : -delta;
    int walked = 0;
    while (walked < steps) {
        int nxt = clampPosition(state, hero->pos + direction);
        if (nxt == hero->pos) {
            break;
        }
        hero->pos = nxt;
        state.moves += 1;
        walked += 1;
        if (state.chambers[nxt - 1].cleared) {
            continue;
        }
        int dmg = trapDamage(state, nxt, hero->def);
        hero->hp -= dmg;
        if (hero->hp <= 0) {
            hero->hp = 0;
            hero->alive = 0;
            break;
        }
    }
    out.push_back("MOVE " + to_string(heroId) + " " + to_string(hero->pos) +
                  " hp=" + to_string(hero->hp) + " alive=" + to_string(hero->alive));
    return out;
}

vector<string> cmdFight(GameState &state, History &hist, const vector<string> &args) {
    vector<string> out;
    if (!arityOk(args, 1)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int heroId = 0;
    if (!parseInteger(args[0], heroId)) {
        out.push_back("ERR INT");
        return out;
    }
    Hero *hero = findHero(state, heroId);
    if (hero == NULL) {
        out.push_back("ERR NO_HERO");
        return out;
    }
    if (!hero->alive) {
        out.push_back("ERR DEAD");
        return out;
    }
    int idx = chamberAt(state, hero->pos);
    if (idx < 0) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (state.chambers[idx].cleared) {
        out.push_back("ERR ALREADY_CLEARED");
        return out;
    }
    pushHistory(hist, state);
    int danger = state.chambers[idx].danger;
    int loot = state.chambers[idx].loot;
    int hit = hero->atk - danger / 2;
    if (hit < 1) {
        hit = 1;
    }
    int rounds = (danger * 2 + hit - 1) / hit;
    int perRound = (danger + 1) / 2 - hero->def / 4;
    if (perRound < 1) {
        perRound = 1;
    }
    int taken = (rounds - 1) * perRound;
    if (taken >= hero->hp) {
        hero->hp = 0;
        hero->alive = 0;
        out.push_back("FIGHT " + to_string(heroId) + " dead=1 pos=" +
                      to_string(hero->pos) + " rounds=" + to_string(rounds));
        return out;
    }
    hero->hp -= taken;
    state.chambers[idx].cleared = 1;
    hero->score += loot * 10 + danger * 3;
    state.lootTotal += loot;
    int item = state.chambers[idx].item;
    hero->bag[item] += 1;
    out.push_back("FIGHT " + to_string(heroId) + " cleared=" + to_string(hero->pos) +
                  " hp=" + to_string(hero->hp) + " score=" + to_string(hero->score) +
                  " item=" + itemName(item) + " rounds=" + to_string(rounds));
    return out;
}

vector<string> cmdUse(GameState &state, History &hist, const vector<string> &args) {
    vector<string> out;
    if (!arityOk(args, 2)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int heroId = 0;
    if (!parseInteger(args[0], heroId)) {
        out.push_back("ERR INT");
        return out;
    }
    int slot = 0;
    if (!itemIndex(args[1], slot)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    Hero *hero = findHero(state, heroId);
    if (hero == NULL) {
        out.push_back("ERR NO_HERO");
        return out;
    }
    if (!hero->alive) {
        out.push_back("ERR DEAD");
        return out;
    }
    if (hero->bag[slot] < 1) {
        out.push_back("ERR NO_ITEM");
        return out;
    }
    pushHistory(hist, state);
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
    out.push_back("USE " + to_string(heroId) + " " + itemName(slot) +
                  " hp=" + to_string(hero->hp) + " atk=" + to_string(hero->atk) +
                  " def=" + to_string(hero->def) + " left=" + to_string(hero->bag[slot]));
    return out;
}
