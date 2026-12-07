#include "common.hpp"

using namespace std;
using namespace engine;

BattleEngine::BattleEngine() = default;

Snapshot BattleEngine::snapshot() const {
    Snapshot state;
    state.tick = tick_;
    state.size = size_;
    state.radius = radius_;
    state.players = registry_.snapshotPlayers();
    return state;
}

void BattleEngine::restore(const Snapshot &state) {
    tick_ = state.tick;
    size_ = state.size;
    radius_ = state.radius;
    registry_.replace(state.players);
    initialized_ = true;
}

Player *BattleEngine::requirePlayer(const string &id) {
    Player *player = registry_.get(id);
    if (player == nullptr) throw ProtocolError("NOTFOUND");
    return player;
}

string BattleEngine::initMatch(const Args &args) {
    lex::ensureArgs(args, {"size", "zone"});
    i64 size = lex::decodeInt(args, "size", false, 100);
    i64 zone = lex::decodeInt(args, "zone", false, size);
    if (size < 50 || size > 1000 || zone < 1 || zone > size) {
        throw ProtocolError("ARG");
    }
    registry_.clear();
    journal_.clear();
    tick_ = 0;
    size_ = size;
    radius_ = zone;
    initialized_ = true;
    ostringstream out;
    out << "OK INIT size=" << size_ << " zone=" << zone << " tick=0";
    return out.str();
}

string BattleEngine::registerPlayer(const Args &args) {
    lex::ensureArgs(args, {"id", "hp", "armor", "weapon", "team", "x", "y", "kits"});
    if (!initialized_) throw ProtocolError("STATE");
    Player player = buildPlayer(args, size_);
    if (registry_.get(player.id) != nullptr) throw ProtocolError("DUP");
    journal_.record(snapshot());
    registry_.add(player);
    ostringstream out;
    out << "OK REGISTER id=" << player.id << " hp=" << player.hp
        << " armor=" << player.armor << " weapon=" << player.weapon
        << " team=" << player.team << " x=" << player.x << " y=" << player.y;
    return out.str();
}

string BattleEngine::act(const Args &args) {
    lex::ensureArgs(args, {"id", "action", "dx", "dy", "target"});
    if (!initialized_) throw ProtocolError("STATE");
    string id = lex::decodeText(args, "id", true);
    Player *player = requirePlayer(id);
    if (!playerAlive(*player)) throw ProtocolError("DEAD");
    string action = lex::decodeText(args, "action", true);
    if (action == "move") return movePlayer(*player, args);
    if (action == "attack") return attackPlayer(*player, args);
    if (action == "heal") return healPlayer(*player, args);
    if (action == "retire") return retirePlayer(*player, args);
    throw ProtocolError("ARG");
}

string BattleEngine::movePlayer(Player &player, const Args &args) {
    lex::ensureArgs(args, {"id", "action", "dx", "dy"});
    i64 dx = lex::decodeInt(args, "dx", false, 0);
    i64 dy = lex::decodeInt(args, "dy", false, 0);
    i64 nx = player.x + dx;
    i64 ny = player.y + dy;
    if (dx == 0 && dy == 0) throw ProtocolError("ARG");
    if (llabs(nx) > size_ || llabs(ny) > size_) throw ProtocolError("RANGE");
    journal_.record(snapshot());
    player.x = nx;
    player.y = ny;
    ++tick_;
    ostringstream out;
    out << "OK ACT id=" << player.id << " action=move x=" << nx << " y=" << ny
        << " dist=" << (llabs(dx) + llabs(dy)) << " tick=" << tick_;
    return out.str();
}

string BattleEngine::attackPlayer(Player &player, const Args &args) {
    lex::ensureArgs(args, {"id", "action", "target"});
    string targetId = lex::decodeText(args, "target", true);
    Player *target = requirePlayer(targetId);
    if (target->id == player.id) throw ProtocolError("ARG");
    if (!playerAlive(*target)) throw ProtocolError("DEAD");
    if (player.team == target->team && player.team != "solo") throw ProtocolError("TEAM");
    const Weapon *weapon = findWeapon(player.weapon);
    i64 distance = playerDistance(player, *target);
    journal_.record(snapshot());
    ++tick_;
    ostringstream out;
    if (distance > weapon->range) {
        out << "OK ACT id=" << player.id << " action=attack target=" << target->id
            << " hit=0 distance=" << distance << " damage=0 hp=" << target->hp
            << " killed=0 tick=" << tick_;
        return out.str();
    }
    i64 absorbed = min(target->armor, weapon->damage * 35LL / 100);
    i64 hpLoss = weapon->damage - absorbed;
    target->armor -= min(target->armor, static_cast<i64>(weapon->damage / 2));
    target->hp = max<i64>(0, target->hp - hpLoss);
    i64 killed = 0;
    if (target->hp == 0) {
        ++target->deaths;
        ++player.kills;
        killed = 1;
    }
    out << "OK ACT id=" << player.id << " action=attack target=" << target->id
        << " hit=1 distance=" << distance << " damage=" << hpLoss
        << " hp=" << target->hp << " killed=" << killed << " tick=" << tick_;
    return out.str();
}

string BattleEngine::healPlayer(Player &player, const Args &args) {
    lex::ensureArgs(args, {"id", "action"});
    if (player.kits <= 0) throw ProtocolError("EMPTY");
    if (player.hp >= 150) throw ProtocolError("FULL");
    journal_.record(snapshot());
    --player.kits;
    player.hp = min<i64>(150, player.hp + 25);
    ++tick_;
    ostringstream out;
    out << "OK ACT id=" << player.id << " action=heal hp=" << player.hp
        << " kits=" << player.kits << " tick=" << tick_;
    return out.str();
}

string BattleEngine::retirePlayer(Player &player, const Args &args) {
    lex::ensureArgs(args, {"id", "action"});
    journal_.record(snapshot());
    string id = player.id;
    registry_.remove(id);
    ++tick_;
    ostringstream out;
    out << "OK ACT id=" << id << " action=retire removed=1 alive="
        << registry_.aliveCount() << " tick=" << tick_;
    return out.str();
}

string BattleEngine::zone(const Args &args) {
    lex::ensureArgs(args, {"radius", "damage"});
    if (!initialized_) throw ProtocolError("STATE");
    i64 radius = lex::decodeInt(args, "radius", true);
    i64 damage = lex::decodeInt(args, "damage", false, 5);
    if (radius < 1 || radius > size_ || damage < 1 || damage > 50) {
        throw ProtocolError("ARG");
    }
    if (radius >= radius_) throw ProtocolError("ZONE");
    journal_.record(snapshot());
    radius_ = radius;
    ++tick_;
    i64 affected = 0;
    i64 eliminated = 0;
    for (auto &entry : registry_.items()) {
        Player &player = entry.second;
        if (!playerAlive(player) || playerInZone(player, radius_)) continue;
        ++affected;
        player.hp = max<i64>(0, player.hp - damage);
        if (player.hp == 0) {
            ++player.deaths;
            ++eliminated;
        }
    }
    ostringstream out;
    out << "OK ZONE radius=" << radius_ << " damage=" << damage
        << " affected=" << affected << " eliminated=" << eliminated
        << " alive=" << registry_.aliveCount() << " tick=" << tick_;
    return out.str();
}

string BattleEngine::rollback(const Args &args) {
    lex::ensureArgs(args, {"steps"});
    i64 steps = lex::decodeInt(args, "steps", false, 1);
    if (steps < 1) throw ProtocolError("RANGE");
    if (journal_.count() == 0) throw ProtocolError("EMPTY");
    if (static_cast<size_t>(steps) > journal_.count()) throw ProtocolError("RANGE");
    Snapshot state;
    journal_.rewind(static_cast<size_t>(steps), state);
    restore(state);
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps << " tick=" << tick_
        << " alive=" << registry_.aliveCount() << " journal=" << journal_.count();
    return out.str();
}

string BattleEngine::query(const Args &args) {
    string mode = lex::decodeText(args, "mode", true);
    if (mode == "id") {
        lex::ensureArgs(args, {"mode", "id"});
        Player *player = requirePlayer(lex::decodeText(args, "id", true));
        return metrics::playerLine(*player, radius_);
    }
    if (mode == "filter") {
        vector<const Player *> rows = search::filterPlayers(registry_, args, radius_);
        ostringstream out;
        out << "OK FILTER n=" << rows.size();
        for (const Player *player : rows) out << "\n" << metrics::playerLine(*player, radius_);
        return out.str();
    }
    if (mode == "top") {
        vector<const Player *> rows = search::topPlayers(registry_, args, radius_);
        ostringstream out;
        out << "OK TOP n=" << rows.size();
        size_t position = 1;
        for (const Player *player : rows) {
            out << "\nRANK pos=" << position << " id=" << player->id
                << " score=" << playerScore(*player, radius_)
                << " kills=" << player->kills << " hp=" << player->hp;
            ++position;
        }
        return out.str();
    }
    if (mode == "stats") {
        lex::ensureArgs(args, {"mode"});
        return metrics::statsLine(registry_, tick_, radius_);
    }
    throw ProtocolError("ARG");
}
