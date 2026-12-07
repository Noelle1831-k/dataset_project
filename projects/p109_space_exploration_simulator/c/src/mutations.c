#include "app.h"

static void finish_tick(Game *game) {
    game->tick += 1;
    game->credits += total_income(game);
}

void cmd_build(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap) {
    if (count != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int sid = 0;
    if (!parse_int(tokens[1], 1, 100000, &sid)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int cls = class_index(tokens[2]);
    if (cls < 0) {
        snprintf(out, cap, "ERR CLASS");
        return;
    }
    if (find_ship(game, sid) != NULL) {
        snprintf(out, cap, "ERR DUP");
        return;
    }
    const ShipClass *row = &ship_table()[cls];
    if (game->credits < row->cost) {
        snprintf(out, cap, "ERR CREDITS");
        return;
    }
    push_history(game);
    game->credits -= row->cost;
    Ship *ship = &game->ships[game->ship_count];
    ship->id = sid;
    ship->cls = cls;
    ship->hull = row->hull + tech_level(game, 3) * tech_table()[2].bonus;
    game->ship_count += 1;
    finish_tick(game);
    snprintf(out, cap, "OK BUILD id=%d class=%s credits=%lld", sid, row->name, game->credits);
}

void cmd_research(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap) {
    if (count != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int tid = 0;
    int tier = 0;
    if (!parse_int(tokens[1], 1, 3, &tid) || !parse_int(tokens[2], 1, 3, &tier)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (tier != tech_level(game, tid) + 1) {
        snprintf(out, cap, "ERR SEQ");
        return;
    }
    const Tech *row = &tech_table()[tid - 1];
    long long cost = (long long)row->cost * tier;
    if (game->credits < cost) {
        snprintf(out, cap, "ERR CREDITS");
        return;
    }
    push_history(game);
    game->credits -= cost;
    game->tech[tid] = tier;
    if (tid == 3) {
        for (int i = 0; i < game->ship_count; i += 1) {
            game->ships[i].hull += row->bonus;
        }
    }
    finish_tick(game);
    snprintf(out, cap, "OK RESEARCH tech=%s level=%d credits=%lld", row->name, tier, game->credits);
}

void cmd_colony(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap) {
    if (count != 4) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int pid = 0;
    int sid = 0;
    int pop = 0;
    if (!parse_int(tokens[1], 1, 6, &pid) || !parse_int(tokens[2], 1, 100000, &sid) ||
        !parse_int(tokens[3], 1, 500, &pop)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    const Planet *row = find_planet(pid);
    if (row == NULL) {
        snprintf(out, cap, "ERR PLANET");
        return;
    }
    if (find_ship(game, sid) == NULL) {
        snprintf(out, cap, "ERR NOENT");
        return;
    }
    if (find_colony(game, pid) != NULL) {
        snprintf(out, cap, "ERR EXISTS");
        return;
    }
    long long fuel_cost = row->dist + (pop + 9) / 10;
    long long supply = 40 + (long long)pop * 5;
    if (game->fuel < fuel_cost) {
        snprintf(out, cap, "ERR FUEL");
        return;
    }
    if (game->credits < supply) {
        snprintf(out, cap, "ERR CREDITS");
        return;
    }
    push_history(game);
    game->fuel -= fuel_cost;
    game->credits -= supply;
    Colony *colony = &game->colonies[game->colony_count];
    colony->pid = pid;
    colony->sid = sid;
    colony->pop = pop;
    game->colony_count += 1;
    finish_tick(game);
    snprintf(out, cap, "OK COLONY planet=%s pid=%d pop=%d credits=%lld fuel=%lld",
             row->name, pid, pop, game->credits, game->fuel);
}

void cmd_raid(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap) {
    if (count != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int pid = 0;
    int sid = 0;
    if (!parse_int(tokens[1], 1, 6, &pid) || !parse_int(tokens[2], 1, 100000, &sid)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    const Planet *row = find_planet(pid);
    if (row == NULL) {
        snprintf(out, cap, "ERR PLANET");
        return;
    }
    if (find_ship(game, sid) == NULL) {
        snprintf(out, cap, "ERR NOENT");
        return;
    }
    if (find_colony(game, pid) != NULL) {
        snprintf(out, cap, "ERR EXISTS");
        return;
    }
    long long fuel_cost = row->dist / 2 + 1;
    if (game->fuel < fuel_cost) {
        snprintf(out, cap, "ERR FUEL");
        return;
    }
    push_history(game);
    game->fuel -= fuel_cost;
    Ship *ship = find_ship(game, sid);
    int attack = ship_power(game, ship);
    long long damage = 0;
    long long reward = 0;
    const char *result = "LOSE";
    if (attack >= row->def) {
        result = "WIN";
        reward = (long long)row->yield * 2;
        damage = row->def / 4;
        game->credits += reward;
    } else {
        damage = row->def - attack;
    }
    ship->hull -= (int)damage;
    const char *status = "ALIVE";
    if (ship->hull <= 0) {
        int index = 0;
        while (index < game->ship_count && game->ships[index].id != sid) {
            index += 1;
        }
        if (index < game->ship_count) {
            for (int i = index + 1; i < game->ship_count; i += 1) {
                game->ships[i - 1] = game->ships[i];
            }
            game->ship_count -= 1;
        }
        status = "DESTROYED";
    }
    finish_tick(game);
    snprintf(out, cap, "OK RAID planet=%s result=%s damage=%lld reward=%lld credits=%lld ship=%s",
             row->name, result, damage, reward, game->credits, status);
}
