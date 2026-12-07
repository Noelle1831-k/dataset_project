#include "app.h"

void cmd_state(const Game *game, char *out, int cap)
{
    size_t used = 0;
    if (!game->init) {
        snprintf(out, cap, "ERR NOINIT");
        return;
    }
    used = (size_t) snprintf(out, cap, "STATE tick=%d hp=%d/%d ammo=%d",
                             game->tick, game->hp, game->maxhp, game->ammo);
    used += (size_t) snprintf(out + used, cap - (int) used, " score=%d x=%d kills=%d",
                              game->score, game->x, game->kills);
    used += (size_t) snprintf(out + used, cap - (int) used, " combo=%d best=%d",
                              game->combo, game->best);
    snprintf(out + used, cap - (int) used, " power=%d armor=%d ammo_up=%d",
             game->power, game->armor_rank, game->ammo_up);
}

int select_enemies(const Game *game, const char *mode, Enemy *out, int cap)
{
    int index = 0;
    int count = 0;
    for (index = 0; index < game->enemy_count; index += 1) {
        const Enemy *record = &game->enemies[index];
        int wanted = 0;
        if (strcmp(mode, "all") == 0) {
            wanted = 1;
        } else if (strcmp(mode, "alive") == 0 && record->alive) {
            wanted = 1;
        } else if (strcmp(mode, "dead") == 0 && !record->alive) {
            wanted = 1;
        }
        if (wanted && count < cap) {
            out[count] = *record;
            count += 1;
        }
    }
    return count;
}
