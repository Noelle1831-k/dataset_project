#include "app.h"

static bool arity(const Tokens *tokens, int expected) {
    if (tokens->overflow) {
        return false;
    }
    return tokens->count == expected;
}

void handle_init(Game *game, History *history, const Tokens *tokens) {
    if (!arity(tokens, 2)) {
        print_err("ARGS");
        return;
    }
    int level = 0;
    bool ok = parse_int(tokens->items[1], &level);
    if (!ok || !in_range(level, 1, 50)) {
        print_err("RANGE");
        return;
    }
    int count = setup_level(game, level);
    history_clear(history);
    printf("OK INIT %d %d\n", level, count);
}

void handle_spawn(Game *game, History *history, const Tokens *tokens) {
    if (!arity(tokens, 7)) {
        print_err("ARGS");
        return;
    }
    const char *eid = tokens->items[1];
    int kind = kind_index(tokens->items[2]);
    int x = 0;
    int y = 0;
    int hp = 0;
    int bounty = 0;
    bool okx = parse_int(tokens->items[3], &x);
    bool oky = parse_int(tokens->items[4], &y);
    bool okhp = parse_int(tokens->items[5], &hp);
    bool okbounty = parse_int(tokens->items[6], &bounty);
    if (!valid_id(eid)) {
        print_err("ARGS");
        return;
    }
    if (kind < 0) {
        print_err("KIND");
        return;
    }
    if (!okx || !oky || !in_range(x, -500, 500) || !in_range(y, -500, 500)) {
        print_err("RANGE");
        return;
    }
    if (!okhp || !okbounty || !in_range(hp, 1, 10000) ||
        !in_range(bounty, 0, 10000)) {
        print_err("RANGE");
        return;
    }
    if (find_enemy(game, eid) != NULL) {
        print_err("DUP");
        return;
    }
    if (game->enemy_count >= MAX_ENEMIES) {
        print_err("FULL");
        return;
    }
    history_record(history, game);
    Enemy *enemy = &game->enemies[game->enemy_count];
    snprintf(enemy->id, sizeof(enemy->id), "%s", eid);
    enemy->kind = kind;
    enemy->x = x;
    enemy->y = y;
    enemy->hp = hp;
    enemy->bounty = bounty;
    enemy->alive = true;
    game->enemy_count += 1;
    printf("OK SPAWN %s\n", eid);
}

void handle_move(Game *game, History *history, const Tokens *tokens) {
    if (!arity(tokens, 4)) {
        print_err("ARGS");
        return;
    }
    const char *eid = tokens->items[1];
    int dx = 0;
    int dy = 0;
    bool okx = parse_int(tokens->items[2], &dx);
    bool oky = parse_int(tokens->items[3], &dy);
    if (!valid_id(eid) || !okx || !oky) {
        print_err("ARGS");
        return;
    }
    if (!in_range(dx, -50, 50) || !in_range(dy, -50, 50)) {
        print_err("RANGE");
        return;
    }
    Enemy *enemy = find_enemy(game, eid);
    if (enemy == NULL || !enemy->alive) {
        print_err("NOTFOUND");
        return;
    }
    int nx = enemy->x + dx;
    int ny = enemy->y + dy;
    if (!in_range(nx, -500, 500) || !in_range(ny, -500, 500)) {
        print_err("BOUNDS");
        return;
    }
    history_record(history, game);
    enemy->x = nx;
    enemy->y = ny;
    printf("OK MOVE %s %d %d\n", eid, nx, ny);
}

void handle_fire(Game *game, History *history, const Tokens *tokens) {
    if (!arity(tokens, 4)) {
        print_err("ARGS");
        return;
    }
    int x = 0;
    int y = 0;
    int damage = 0;
    bool okx = parse_int(tokens->items[1], &x);
    bool oky = parse_int(tokens->items[2], &y);
    bool okd = parse_int(tokens->items[3], &damage);
    if (!okx || !oky || !okd) {
        print_err("ARGS");
        return;
    }
    if (!in_range(x, -500, 500) || !in_range(y, -500, 500)) {
        print_err("RANGE");
        return;
    }
    if (!in_range(damage, 1, 5000)) {
        print_err("RANGE");
        return;
    }
    history_record(history, game);
    game->shots += 1;
    int effective = damage + game->weapon * 5;
    int hits = 0;
    int destroyed = 0;
    int i = 0;
    while (i < game->enemy_count) {
        Enemy *enemy = &game->enemies[i];
        if (!enemy->alive || enemy->x != x || enemy->y != y) {
            i += 1;
            continue;
        }
        hits += 1;
        enemy->hp -= effective;
        if (enemy->hp <= 0) {
            enemy->alive = false;
            game->kills += 1;
            game->credits += enemy->bounty;
            destroyed += 1;
        }
        i += 1;
    }
    printf("OK FIRE %d %d\n", hits, destroyed);
}

void handle_upgrade(Game *game, History *history, const Tokens *tokens) {
    if (!arity(tokens, 3)) {
        print_err("ARGS");
        return;
    }
    int module = module_index(tokens->items[1]);
    int delta = 0;
    bool ok = parse_int(tokens->items[2], &delta);
    if (module < 0) {
        print_err("KIND");
        return;
    }
    if (!ok) {
        print_err("ARGS");
        return;
    }
    if (!in_range(delta, 1, 5)) {
        print_err("RANGE");
        return;
    }
    int old = game->weapon;
    if (module == 1) {
        old = game->shield;
    } else if (module == 2) {
        old = game->engine;
    }
    if (old + delta > 10) {
        print_err("RANGE");
        return;
    }
    int cost = delta * (20 + 10 * old);
    if (game->credits < cost) {
        print_err("CREDITS");
        return;
    }
    history_record(history, game);
    game->credits -= cost;
    if (module == 0) {
        game->weapon += delta;
    } else if (module == 1) {
        game->shield += delta;
        game->max_hp += 50 * delta;
        game->hp += 50 * delta;
    } else {
        game->engine += delta;
    }
    printf("OK UPGRADE %s %d %d\n", tokens->items[1], old + delta, cost);
}
