#include "app.h"

static int alive_summary(const Game *game, int *hp_sum)
{
    int index = 0;
    int count = 0;
    int total = 0;
    for (index = 0; index < game->enemy_count; index += 1) {
        if (game->enemies[index].alive) {
            count += 1;
            total += game->enemies[index].hp;
        }
    }
    *hp_sum = total;
    return count;
}

static int dead_summary(const Game *game, int *reward_sum)
{
    int index = 0;
    int count = 0;
    int total = 0;
    for (index = 0; index < game->enemy_count; index += 1) {
        if (!game->enemies[index].alive) {
            count += 1;
            total += game->enemies[index].reward;
        }
    }
    *reward_sum = total;
    return count;
}

int mean_hp(const Game *game)
{
    int hp_sum = 0;
    int alive = alive_summary(game, &hp_sum);
    if (alive == 0) {
        return 0;
    }
    return hp_sum / alive;
}

int health_percent(const Game *game)
{
    int index = 0;
    int hp_sum = 0;
    int max_sum = 0;
    for (index = 0; index < game->enemy_count; index += 1) {
        if (game->enemies[index].alive) {
            hp_sum += game->enemies[index].hp;
            max_sum += game->enemies[index].maxhp;
        }
    }
    if (max_sum == 0) {
        return 0;
    }
    return (hp_sum * 100) / max_sum;
}

void cmd_stats(const Game *game, char *out, int cap)
{
    int hp_sum = 0;
    int reward_sum = 0;
    int alive = 0;
    int dead = 0;
    if (!game->init) {
        snprintf(out, cap, "ERR NOINIT");
        return;
    }
    alive = alive_summary(game, &hp_sum);
    dead = dead_summary(game, &reward_sum);
    snprintf(out, cap,
             "STATS n=%d a=%d d=%d kills=%d hp=%d reward=%d mean=%d pct=%d best=%d score=%d",
             game->enemy_count, alive, dead, game->kills, hp_sum, reward_sum,
             mean_hp(game), health_percent(game), game->best, game->score);
}
