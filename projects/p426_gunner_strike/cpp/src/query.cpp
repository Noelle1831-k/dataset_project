#include "app.hpp"

std::string cmd_state(const Game &game)
{
    if (!game.init) {
        return "ERR NOINIT";
    }
    std::string out = "STATE tick=" + std::to_string(game.tick);
    out += " hp=" + std::to_string(game.hp) + "/" + std::to_string(game.maxhp);
    out += " ammo=" + std::to_string(game.ammo);
    out += " score=" + std::to_string(game.score);
    out += " x=" + std::to_string(game.x);
    out += " kills=" + std::to_string(game.kills);
    out += " combo=" + std::to_string(game.combo);
    out += " best=" + std::to_string(game.best);
    out += " power=" + std::to_string(game.power);
    out += " armor=" + std::to_string(game.armor_rank);
    out += " ammo_up=" + std::to_string(game.ammo_up);
    return out;
}

int select_enemies(const Game &game, const std::string &mode, std::vector<Enemy> &out)
{
    out.clear();
    for (std::size_t i = 0; i < game.enemies.size(); i += 1) {
        const Enemy &record = game.enemies[i];
        if (mode == "all") {
            out.push_back(record);
        } else if (mode == "alive" && record.alive) {
            out.push_back(record);
        } else if (mode == "dead" && !record.alive) {
            out.push_back(record);
        }
    }
    return (int) out.size();
}
