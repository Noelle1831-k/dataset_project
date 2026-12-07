#include "app.hpp"

static int alive_summary(const Game &game, int *hp_sum)
{
    int count = 0;
    int total = 0;
    for (std::size_t i = 0; i < game.enemies.size(); i += 1) {
        if (game.enemies[i].alive) {
            count += 1;
            total += game.enemies[i].hp;
        }
    }
    *hp_sum = total;
    return count;
}

static int dead_summary(const Game &game, int *reward_sum)
{
    int count = 0;
    int total = 0;
    for (std::size_t i = 0; i < game.enemies.size(); i += 1) {
        if (!game.enemies[i].alive) {
            count += 1;
            total += game.enemies[i].reward;
        }
    }
    *reward_sum = total;
    return count;
}

int mean_hp(const Game &game)
{
    int hp_sum = 0;
    int alive = alive_summary(game, &hp_sum);
    if (alive == 0) {
        return 0;
    }
    return hp_sum / alive;
}

int health_percent(const Game &game)
{
    int hp_sum = 0;
    int max_sum = 0;
    for (std::size_t i = 0; i < game.enemies.size(); i += 1) {
        if (game.enemies[i].alive) {
            hp_sum += game.enemies[i].hp;
            max_sum += game.enemies[i].maxhp;
        }
    }
    if (max_sum == 0) {
        return 0;
    }
    return (hp_sum * 100) / max_sum;
}

std::string cmd_stats(const Game &game)
{
    if (!game.init) {
        return "ERR NOINIT";
    }
    int hp_sum = 0;
    int reward_sum = 0;
    int alive = alive_summary(game, &hp_sum);
    int dead = dead_summary(game, &reward_sum);
    std::string out = "STATS n=" + std::to_string((int) game.enemies.size());
    out += " a=" + std::to_string(alive) + " d=" + std::to_string(dead);
    out += " kills=" + std::to_string(game.kills);
    out += " hp=" + std::to_string(hp_sum);
    out += " reward=" + std::to_string(reward_sum);
    out += " mean=" + std::to_string(mean_hp(game));
    out += " pct=" + std::to_string(health_percent(game));
    out += " best=" + std::to_string(game.best);
    out += " score=" + std::to_string(game.score);
    return out;
}
