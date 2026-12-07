#include "app.hpp"

std::string cmd_init(Game &game, const std::vector<std::string> &args)
{
    if (args.size() != 2) {
        return "ERR ARG";
    }
    int hp = 0;
    int ammo = 0;
    if (!parse_int(args[0], &hp) || !parse_int(args[1], &ammo)) {
        return "ERR ARG";
    }
    if (hp < 1 || hp > 1000) {
        return "ERR RANGE";
    }
    if (ammo < 0 || ammo > 500) {
        return "ERR RANGE";
    }
    state_reset(game, hp, ammo);
    return "INIT " + std::to_string(hp) + " " + std::to_string(ammo);
}

std::string cmd_spawn(Game &game, const std::vector<std::string> &args)
{
    if (args.size() != 4) {
        return "ERR ARG";
    }
    if (!game.init) {
        return "ERR NOINIT";
    }
    std::string eid;
    if (!parse_id(args[0], &eid)) {
        return "ERR ID";
    }
    if (find_enemy(game, eid) >= 0) {
        return "ERR DUP";
    }
    int hp = 0;
    int armor = 0;
    int reward = 0;
    if (!parse_int(args[1], &hp) || !parse_int(args[2], &armor)
        || !parse_int(args[3], &reward)) {
        return "ERR ARG";
    }
    if (hp < 1 || hp > 9999) {
        return "ERR RANGE";
    }
    if (armor < 0 || armor > 999) {
        return "ERR RANGE";
    }
    if (reward < 0 || reward > 9999) {
        return "ERR RANGE";
    }
    if (roster_size(game) >= MAX_ENEMIES) {
        return "ERR CAP";
    }
    history_push(game);
    int index = add_enemy(game, eid, hp, armor, reward);
    return "SPAWN " + eid + " " + std::to_string(index + 1);
}

std::string cmd_fire(Game &game, const std::vector<std::string> &args)
{
    if (args.size() != 2) {
        return "ERR ARG";
    }
    if (!game.init) {
        return "ERR NOINIT";
    }
    if (game.hp <= 0) {
        return "ERR DEAD";
    }
    Weapon spec;
    if (!weapon_lookup(args[1], &spec)) {
        return "ERR WEAPON";
    }
    int index = find_enemy(game, args[0]);
    if (index < 0) {
        return "ERR NOENT";
    }
    if (!game.enemies[index].alive) {
        return "ERR DEADTARGET";
    }
    if (game.ammo < spec.cost) {
        return "ERR AMMO";
    }
    history_push(game);
    game.ammo -= spec.cost;
    game.tick += 1;
    int damage = spec.base + game.power * 9 - game.enemies[index].armor;
    if (damage < 1) {
        damage = 1;
    }
    game.enemies[index].hp -= damage;
    if (game.enemies[index].hp <= 0) {
        game.enemies[index].hp = 0;
        game.enemies[index].alive = false;
        game.kills += 1;
        game.combo += 1;
        if (game.combo > game.best) {
            game.best = game.combo;
        }
        int bonus = game.enemies[index].reward + game.combo * 5;
        game.score += bonus;
        return "HIT " + args[0] + " " + std::to_string(damage)
            + " DOWN " + std::to_string(bonus) + " " + std::to_string(game.score);
    }
    game.combo = 0;
    int retaliation = 3 + game.enemies[index].maxhp / 10
        + game.enemies[index].armor / 4 - game.armor_rank * 3;
    if (retaliation > 0) {
        game.hp -= retaliation;
        if (game.hp < 0) {
            game.hp = 0;
        }
    }
    return "HIT " + args[0] + " " + std::to_string(damage) + " HP "
        + std::to_string(game.enemies[index].hp) + " SELF " + std::to_string(game.hp);
}

std::string cmd_move(Game &game, const std::vector<std::string> &args)
{
    if (args.size() != 1) {
        return "ERR ARG";
    }
    if (!game.init) {
        return "ERR NOINIT";
    }
    if (game.hp <= 0) {
        return "ERR DEAD";
    }
    int delta = 0;
    if (!parse_int(args[0], &delta) || delta == 0) {
        return "ERR ARG";
    }
    if (delta > 50 || delta < -50) {
        return "ERR RANGE";
    }
    int next_x = game.x + delta;
    if (next_x < -X_LIMIT || next_x > X_LIMIT) {
        return "ERR BOUNDS";
    }
    history_push(game);
    game.x = next_x;
    game.tick += 1;
    return "MOVE " + std::to_string(next_x) + " " + std::to_string(game.tick);
}

std::string cmd_upgrade(Game &game, const std::vector<std::string> &args)
{
    if (args.size() != 1) {
        return "ERR ARG";
    }
    if (!game.init) {
        return "ERR NOINIT";
    }
    int ability = ability_index(args[0]);
    if (ability < 0) {
        return "ERR ABILITY";
    }
    int rank = 0;
    if (ability == 0) {
        rank = game.power;
    } else if (ability == 1) {
        rank = game.armor_rank;
    } else {
        rank = game.ammo_up;
    }
    if (rank >= 3) {
        return "ERR MAX";
    }
    int cost = upgrade_cost(ability, rank);
    if (game.score < cost) {
        return "ERR FUNDS";
    }
    history_push(game);
    game.score -= cost;
    if (ability == 0) {
        game.power += 1;
    } else if (ability == 1) {
        game.armor_rank += 1;
        game.maxhp += 20;
        game.hp += 20;
        if (game.hp > game.maxhp) {
            game.hp = game.maxhp;
        }
    } else {
        game.ammo_up += 1;
        game.ammo += 20;
    }
    game.tick += 1;
    return "UPGRADE " + args[0] + " " + std::to_string(rank + 1) + " "
        + std::to_string(cost) + " " + std::to_string(game.score);
}
