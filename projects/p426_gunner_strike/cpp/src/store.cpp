#include "app.hpp"

void state_new(Game &game)
{
    game.init = 0;
    game.hp = 0;
    game.maxhp = 0;
    game.ammo = 0;
    game.score = 0;
    game.tick = 0;
    game.x = 0;
    game.kills = 0;
    game.combo = 0;
    game.best = 0;
    game.power = 0;
    game.armor_rank = 0;
    game.ammo_up = 0;
    game.enemies.clear();
    game.history.clear();
}

void state_reset(Game &game, int hp, int ammo)
{
    game.init = 1;
    game.hp = hp;
    game.maxhp = hp;
    game.ammo = ammo;
    game.score = 0;
    game.tick = 0;
    game.x = 0;
    game.kills = 0;
    game.combo = 0;
    game.best = 0;
    game.power = 0;
    game.armor_rank = 0;
    game.ammo_up = 0;
    game.enemies.clear();
    game.history.clear();
}

int find_enemy(const Game &game, const std::string &id)
{
    for (std::size_t i = 0; i < game.enemies.size(); i += 1) {
        if (game.enemies[i].id == id) {
            return (int) i;
        }
    }
    return -1;
}

int add_enemy(Game &game, const std::string &id, int hp, int armor, int reward)
{
    Enemy record;
    record.id = id;
    record.hp = hp;
    record.maxhp = hp;
    record.armor = armor;
    record.reward = reward;
    record.alive = true;
    game.enemies.push_back(record);
    return (int) game.enemies.size() - 1;
}

int roster_size(const Game &game)
{
    return (int) game.enemies.size();
}

int alive_count(const Game &game)
{
    int count = 0;
    for (std::size_t i = 0; i < game.enemies.size(); i += 1) {
        if (game.enemies[i].alive) {
            count += 1;
        }
    }
    return count;
}
