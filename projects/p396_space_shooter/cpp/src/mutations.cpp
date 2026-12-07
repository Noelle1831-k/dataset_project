#include "app.hpp"

using namespace std;

vector<string> handle_init(Game &game, History &history,
                           const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {err("ARGS")};
    }
    int level = 0;
    bool ok = parse_int(tokens[1], level);
    if (!ok || !in_range(level, 1, 50)) {
        return {err("RANGE")};
    }
    int count = setup_level(game, level);
    history_clear(history);
    return {"OK INIT " + to_string(level) + " " + to_string(count)};
}

vector<string> handle_spawn(Game &game, History &history,
                            const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return {err("ARGS")};
    }
    const string &eid = tokens[1];
    int kind = kind_index(tokens[2]);
    int x = 0;
    int y = 0;
    int hp = 0;
    int bounty = 0;
    bool okx = parse_int(tokens[3], x);
    bool oky = parse_int(tokens[4], y);
    bool okhp = parse_int(tokens[5], hp);
    bool okbounty = parse_int(tokens[6], bounty);
    if (!valid_id(eid)) {
        return {err("ARGS")};
    }
    if (kind < 0) {
        return {err("KIND")};
    }
    if (!okx || !oky || !in_range(x, -500, 500) || !in_range(y, -500, 500)) {
        return {err("RANGE")};
    }
    if (!okhp || !okbounty || !in_range(hp, 1, 10000) ||
        !in_range(bounty, 0, 10000)) {
        return {err("RANGE")};
    }
    if (find_enemy(game, eid) != NULL) {
        return {err("DUP")};
    }
    if ((int)game.enemies.size() >= MAX_ENEMIES) {
        return {err("FULL")};
    }
    history_record(history, game);
    Enemy enemy;
    enemy.id = eid;
    enemy.kind = kind;
    enemy.x = x;
    enemy.y = y;
    enemy.hp = hp;
    enemy.bounty = bounty;
    enemy.alive = true;
    game.enemies.push_back(enemy);
    return {"OK SPAWN " + eid};
}

vector<string> handle_move(Game &game, History &history,
                           const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return {err("ARGS")};
    }
    const string &eid = tokens[1];
    int dx = 0;
    int dy = 0;
    bool okx = parse_int(tokens[2], dx);
    bool oky = parse_int(tokens[3], dy);
    if (!valid_id(eid) || !okx || !oky) {
        return {err("ARGS")};
    }
    if (!in_range(dx, -50, 50) || !in_range(dy, -50, 50)) {
        return {err("RANGE")};
    }
    Enemy *enemy = find_enemy(game, eid);
    if (enemy == NULL || !enemy->alive) {
        return {err("NOTFOUND")};
    }
    int nx = enemy->x + dx;
    int ny = enemy->y + dy;
    if (!in_range(nx, -500, 500) || !in_range(ny, -500, 500)) {
        return {err("BOUNDS")};
    }
    history_record(history, game);
    enemy->x = nx;
    enemy->y = ny;
    return {"OK MOVE " + eid + " " + to_string(nx) + " " + to_string(ny)};
}

vector<string> handle_fire(Game &game, History &history,
                           const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return {err("ARGS")};
    }
    int x = 0;
    int y = 0;
    int damage = 0;
    bool okx = parse_int(tokens[1], x);
    bool oky = parse_int(tokens[2], y);
    bool okd = parse_int(tokens[3], damage);
    if (!okx || !oky || !okd) {
        return {err("ARGS")};
    }
    if (!in_range(x, -500, 500) || !in_range(y, -500, 500)) {
        return {err("RANGE")};
    }
    if (!in_range(damage, 1, 5000)) {
        return {err("RANGE")};
    }
    history_record(history, game);
    game.shots += 1;
    int effective = damage + game.weapon * 5;
    int hits = 0;
    int destroyed = 0;
    for (size_t i = 0; i < game.enemies.size(); i += 1) {
        Enemy &enemy = game.enemies[i];
        if (!enemy.alive || enemy.x != x || enemy.y != y) {
            continue;
        }
        hits += 1;
        enemy.hp -= effective;
        if (enemy.hp <= 0) {
            enemy.alive = false;
            game.kills += 1;
            game.credits += enemy.bounty;
            destroyed += 1;
        }
    }
    return {"OK FIRE " + to_string(hits) + " " + to_string(destroyed)};
}

vector<string> handle_upgrade(Game &game, History &history,
                              const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return {err("ARGS")};
    }
    int module = module_index(tokens[1]);
    int delta = 0;
    bool ok = parse_int(tokens[2], delta);
    if (module < 0) {
        return {err("KIND")};
    }
    if (!ok) {
        return {err("ARGS")};
    }
    if (!in_range(delta, 1, 5)) {
        return {err("RANGE")};
    }
    int old = game.weapon;
    if (module == 1) {
        old = game.shield;
    } else if (module == 2) {
        old = game.engine;
    }
    if (old + delta > 10) {
        return {err("RANGE")};
    }
    int cost = delta * (20 + 10 * old);
    if (game.credits < cost) {
        return {err("CREDITS")};
    }
    history_record(history, game);
    game.credits -= cost;
    if (module == 0) {
        game.weapon += delta;
    } else if (module == 1) {
        game.shield += delta;
        game.max_hp += 50 * delta;
        game.hp += 50 * delta;
    } else {
        game.engine += delta;
    }
    return {"OK UPGRADE " + tokens[1] + " " + to_string(old + delta) + " " +
            to_string(cost)};
}
