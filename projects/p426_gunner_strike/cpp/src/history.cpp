#include "app.hpp"

static Snapshot take_snapshot(const Game &game)
{
    Snapshot snap;
    snap.init = game.init;
    snap.hp = game.hp;
    snap.maxhp = game.maxhp;
    snap.ammo = game.ammo;
    snap.score = game.score;
    snap.tick = game.tick;
    snap.x = game.x;
    snap.kills = game.kills;
    snap.combo = game.combo;
    snap.best = game.best;
    snap.power = game.power;
    snap.armor_rank = game.armor_rank;
    snap.ammo_up = game.ammo_up;
    snap.enemies = game.enemies;
    return snap;
}

static void apply_snapshot(Game &game, const Snapshot &snap)
{
    game.init = snap.init;
    game.hp = snap.hp;
    game.maxhp = snap.maxhp;
    game.ammo = snap.ammo;
    game.score = snap.score;
    game.tick = snap.tick;
    game.x = snap.x;
    game.kills = snap.kills;
    game.combo = snap.combo;
    game.best = snap.best;
    game.power = snap.power;
    game.armor_rank = snap.armor_rank;
    game.ammo_up = snap.ammo_up;
    game.enemies = snap.enemies;
}

void history_push(Game &game)
{
    game.history.push_back(take_snapshot(game));
    while ((int) game.history.size() > MAX_HISTORY) {
        game.history.erase(game.history.begin());
    }
}

int history_depth(const Game &game)
{
    return (int) game.history.size();
}

std::string cmd_undo(Game &game)
{
    if (game.history.empty()) {
        return "ERR EMPTY";
    }
    Snapshot snap = game.history.back();
    game.history.pop_back();
    apply_snapshot(game, snap);
    return "UNDO " + std::to_string(game.tick) + " " + std::to_string(game.score);
}
