#include "app.h"

void state_new(Game *game)
{
    memset(game, 0, sizeof(Game));
}

void state_reset(Game *game, int hp, int ammo)
{
    memset(game, 0, sizeof(Game));
    game->init = 1;
    game->hp = hp;
    game->maxhp = hp;
    game->ammo = ammo;
}

int find_enemy(const Game *game, const char *id)
{
    int index = 0;
    for (index = 0; index < game->enemy_count; index += 1) {
        if (strcmp(game->enemies[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

int add_enemy(Game *game, const char *id, int hp, int armor, int reward)
{
    Enemy *record = NULL;
    if (game->enemy_count >= MAX_ENEMIES) {
        return -1;
    }
    record = &game->enemies[game->enemy_count];
    memset(record, 0, sizeof(Enemy));
    memcpy(record->id, id, strlen(id) + 1);
    record->hp = hp;
    record->maxhp = hp;
    record->armor = armor;
    record->reward = reward;
    record->alive = 1;
    game->enemy_count += 1;
    return game->enemy_count - 1;
}

int roster_size(const Game *game)
{
    return game->enemy_count;
}

int alive_count(const Game *game)
{
    int index = 0;
    int count = 0;
    for (index = 0; index < game->enemy_count; index += 1) {
        if (game->enemies[index].alive) {
            count += 1;
        }
    }
    return count;
}
