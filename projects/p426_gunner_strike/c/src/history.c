#include "app.h"

static void take_snapshot(const Game *game, Snapshot *snap)
{
    memset(snap, 0, sizeof(Snapshot));
    snap->init = game->init;
    snap->hp = game->hp;
    snap->maxhp = game->maxhp;
    snap->ammo = game->ammo;
    snap->score = game->score;
    snap->tick = game->tick;
    snap->x = game->x;
    snap->kills = game->kills;
    snap->combo = game->combo;
    snap->best = game->best;
    snap->power = game->power;
    snap->armor_rank = game->armor_rank;
    snap->ammo_up = game->ammo_up;
    memcpy(snap->enemies, game->enemies, sizeof(Enemy) * (size_t) game->enemy_count);
    snap->enemy_count = game->enemy_count;
}

static void apply_snapshot(Game *game, const Snapshot *snap)
{
    game->init = snap->init;
    game->hp = snap->hp;
    game->maxhp = snap->maxhp;
    game->ammo = snap->ammo;
    game->score = snap->score;
    game->tick = snap->tick;
    game->x = snap->x;
    game->kills = snap->kills;
    game->combo = snap->combo;
    game->best = snap->best;
    game->power = snap->power;
    game->armor_rank = snap->armor_rank;
    game->ammo_up = snap->ammo_up;
    memset(game->enemies, 0, sizeof(game->enemies));
    memcpy(game->enemies, snap->enemies, sizeof(Enemy) * (size_t) snap->enemy_count);
    game->enemy_count = snap->enemy_count;
}

void history_push(Game *game)
{
    int index = 0;
    if (game->history_count >= MAX_HISTORY) {
        for (index = 1; index < MAX_HISTORY; index += 1) {
            game->history[index - 1] = game->history[index];
        }
        game->history_count = MAX_HISTORY - 1;
    }
    take_snapshot(game, &game->history[game->history_count]);
    game->history_count += 1;
}

int history_depth(const Game *game)
{
    return game->history_count;
}

void cmd_undo(Game *game, int argc, char *out, int cap)
{
    if (argc != 0) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (game->history_count == 0) {
        snprintf(out, cap, "ERR EMPTY");
        return;
    }
    game->history_count -= 1;
    apply_snapshot(game, &game->history[game->history_count]);
    snprintf(out, cap, "UNDO %d %d", game->tick, game->score);
}
