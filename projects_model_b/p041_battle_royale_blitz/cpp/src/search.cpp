#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Filters {
    bool hasTeam = false;
    bool hasWeapon = false;
    string team;
    string weapon;
    i64 radius = 0;
};

Filters validateFilters(const Args &args, const vector<string> &allowed, i64 radius) {
    lex::ensureArgs(args, allowed);
    Filters filters;
    filters.radius = radius;
    filters.hasTeam = lex::hasArg(args, "team");
    filters.hasWeapon = lex::hasArg(args, "weapon");
    if (filters.hasTeam) {
        filters.team = lex::decodeText(args, "team");
        if (!validTeam(filters.team)) throw ProtocolError("ARG");
    }
    if (filters.hasWeapon) {
        filters.weapon = lex::decodeText(args, "weapon");
        if (findWeapon(filters.weapon) == nullptr) throw ProtocolError("ARG");
    }
    return filters;
}

bool matches(const Player &player, const Filters &filters) {
    if (filters.hasTeam && player.team != filters.team) return false;
    if (filters.hasWeapon && player.weapon != filters.weapon) return false;
    return true;
}

bool filterLess(const Player *left, const Player *right, i64 radius, const string &order) {
    if (order == "score") {
        i64 leftScore = playerScore(*left, radius);
        i64 rightScore = playerScore(*right, radius);
        if (leftScore != rightScore) return leftScore > rightScore;
    } else if (order == "hp") {
        if (left->hp != right->hp) return left->hp > right->hp;
    }
    return left->id < right->id;
}

bool topLess(const Player *left, const Player *right, i64 radius, const string &order) {
    if (order == "kills") {
        if (left->kills != right->kills) return left->kills > right->kills;
        i64 leftScore = playerScore(*left, radius);
        i64 rightScore = playerScore(*right, radius);
        if (leftScore != rightScore) return leftScore > rightScore;
    } else if (order == "hp") {
        if (left->hp != right->hp) return left->hp > right->hp;
        if (left->armor != right->armor) return left->armor > right->armor;
    } else {
        i64 leftScore = playerScore(*left, radius);
        i64 rightScore = playerScore(*right, radius);
        if (leftScore != rightScore) return leftScore > rightScore;
        if (left->kills != right->kills) return left->kills > right->kills;
    }
    return left->id < right->id;
}

} // namespace

vector<const Player *> search::filterPlayers(const Registry &registry,
                                             const Args &args, i64 radius) {
    Filters filters = validateFilters(
        args, {"mode", "team", "weapon", "status", "minhp", "maxhp", "sort", "limit"},
        radius);
    string status = lex::decodeText(args, "status", false, "alive");
    if (status != "alive" && status != "dead" && status != "all") {
        throw ProtocolError("ARG");
    }
    i64 minhp = lex::decodeInt(args, "minhp", false, 0);
    i64 maxhp = lex::decodeInt(args, "maxhp", false, 150);
    string order = lex::decodeText(args, "sort", false, "id");
    i64 limit = lex::decodeInt(args, "limit", false, 10);
    if (minhp < 0 || minhp > 150 || maxhp < 0 || maxhp > 150 || minhp > maxhp) {
        throw ProtocolError("ARG");
    }
    if (order != "id" && order != "score" && order != "hp") throw ProtocolError("ARG");
    if (limit < 1 || limit > 100) throw ProtocolError("ARG");
    vector<const Player *> rows;
    for (const Player *player : registry.pointers()) {
        if (!matches(*player, filters)) continue;
        if (status != "all" && playerStatus(*player) != status) continue;
        if (player->hp < minhp || player->hp > maxhp) continue;
        rows.push_back(player);
    }
    sort(rows.begin(), rows.end(), [radius, order](const Player *left, const Player *right) {
        return filterLess(left, right, radius, order);
    });
    if (rows.size() > static_cast<size_t>(limit)) rows.resize(static_cast<size_t>(limit));
    return rows;
}

vector<const Player *> search::topPlayers(const Registry &registry,
                                          const Args &args, i64 radius) {
    Filters filters = validateFilters(
        args, {"mode", "top", "sort", "status", "team", "weapon"}, radius);
    i64 top = lex::decodeInt(args, "top", false, 3);
    string order = lex::decodeText(args, "sort", false, "score");
    string status = lex::decodeText(args, "status", false, "alive");
    if (top < 1 || top > 20) throw ProtocolError("ARG");
    if (order != "score" && order != "kills" && order != "hp") throw ProtocolError("ARG");
    if (status != "alive" && status != "all") throw ProtocolError("ARG");
    vector<const Player *> rows;
    for (const Player *player : registry.pointers()) {
        if (status == "alive" && !playerAlive(*player)) continue;
        if (!matches(*player, filters)) continue;
        rows.push_back(player);
    }
    sort(rows.begin(), rows.end(), [radius, order](const Player *left, const Player *right) {
        return topLess(left, right, radius, order);
    });
    if (rows.size() > static_cast<size_t>(top)) rows.resize(static_cast<size_t>(top));
    return rows;
}
