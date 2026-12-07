#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool validId(const string &id) {
    if (id.size() < 2 || id.size() > 12) return false;
    for (char ch : id) {
        if (!(islower(static_cast<unsigned char>(ch)) || isdigit(static_cast<unsigned char>(ch)) ||
              ch == '_')) return false;
    }
    return true;
}

} // namespace

const Weapon *engine::findWeapon(const string &name) {
    static const map<string, Weapon> weapons = {
        {"pistol", {20, 18}}, {"smg", {30, 14}},
        {"rifle", {60, 26}}, {"sniper", {100, 40}},
    };
    auto found = weapons.find(name);
    return found == weapons.end() ? nullptr : &found->second;
}

bool engine::validTeam(const string &name) {
    return name == "alpha" || name == "beta" || name == "solo";
}

bool engine::playerAlive(const Player &player) {
    return player.hp > 0;
}

string engine::playerStatus(const Player &player) {
    return playerAlive(player) ? "alive" : "dead";
}

bool engine::playerInZone(const Player &player, i64 radius) {
    return player.x * player.x + player.y * player.y <= radius * radius;
}

i64 engine::playerScore(const Player &player, i64 radius) {
    i64 bonus = playerInZone(player, radius) ? 40 : 0;
    return player.kills * 100 + player.hp * 2 + player.armor * 3 +
           player.kits * 5 + bonus;
}

i64 engine::playerDistance(const Player &left, const Player &right) {
    return llabs(left.x - right.x) + llabs(left.y - right.y);
}

Player engine::buildPlayer(const Args &args, i64 size) {
    string id = lex::decodeText(args, "id", true);
    if (!validId(id)) throw ProtocolError("ARG");
    i64 hp = lex::decodeInt(args, "hp", false, 100);
    i64 armor = lex::decodeInt(args, "armor", false, 0);
    i64 kits = lex::decodeInt(args, "kits", false, 1);
    i64 x = lex::decodeInt(args, "x", false, 0);
    i64 y = lex::decodeInt(args, "y", false, 0);
    string weapon = lex::decodeText(args, "weapon", false, "pistol");
    string team = lex::decodeText(args, "team", false, "solo");
    if (hp < 1 || hp > 150 || armor < 0 || armor > 100) throw ProtocolError("ARG");
    if (kits < 0 || kits > 10 || llabs(x) > size || llabs(y) > size) {
        throw ProtocolError("ARG");
    }
    if (findWeapon(weapon) == nullptr || !validTeam(team)) throw ProtocolError("ARG");
    Player player;
    player.id = id;
    player.team = team;
    player.weapon = weapon;
    player.hp = hp;
    player.armor = armor;
    player.x = x;
    player.y = y;
    player.kits = kits;
    return player;
}
