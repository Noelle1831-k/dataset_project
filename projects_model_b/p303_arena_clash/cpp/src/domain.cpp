#include "common.hpp"

namespace engine {

int Player::score() const {
    return wins * 1000 + damage * 10 + hp;
}

Player Player::clone() const {
    return *this;
}

Player build_player(const std::string& pid, const std::string& hero,
                    const std::string& team, int attack, int defense) {
    const int bonus_attack = hero == "blade" ? 2 : 0;
    const int bonus_defense = hero == "guard" ? 2 : 0;
    const int bonus_hp = hero == "scout" ? 10 : 0;

    Player player;
    player.hero = hero;
    player.team = team;
    player.attack = attack + bonus_attack;
    player.defense = defense + bonus_defense;
    player.max_hp = 100 + defense * 5 + bonus_hp;
    player.pid = pid;
    player.hp = player.max_hp;
    player.status = Status::Active;
    return player;
}

}  // namespace engine
