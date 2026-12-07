#include "common.hpp"

using namespace std;
using namespace engine;

Operations::Operations(Registry& target, Journal& history)
    : registry(target), journal(history) {}

void Operations::commit(const string& label) {
    journal.push(registry.snapshot(), tick, label);
    tick += 1;
}

Player& Operations::living(i64 id) {
    Player* player = nullptr;
    if (registry.lookup(id, player) == Status::NotFound) {
        throw CommandError("NOT_FOUND");
    }
    if (!isAlive(*player)) {
        throw CommandError("STATE");
    }
    return *player;
}

string Operations::registerPlayer(const Options& opts) {
    ensureOptions(opts, {"id", "name", "team", "weapon"},
                  {"id", "name", "team", "weapon"});
    i64 id = readInt(opts, "id", 1, 999);
    string name = opts.at("name");
    string team = readChoice(opts, "team", {"red", "blue"});
    string weapon = readChoice(opts, "weapon", {"rifle", "shotgun", "sniper"});
    if (!validName(name)) {
        throw CommandError("ARG");
    }
    if (registry.count() >= MAX_PLAYERS) {
        throw CommandError("FULL");
    }
    if (registry.containsId(id) || registry.containsName(name)) {
        throw CommandError("EXISTS");
    }
    journal.push(registry.snapshot(), tick, "REGISTER");
    registry.add(buildPlayer(id, name, team, weapon));
    ostringstream out;
    out << "OK REGISTER id=" << id << " name=" << name << " tick=" << tick
        << " players=" << registry.count();
    return out.str();
}

string Operations::fire(Player& actor, i64 id, const Options& opts) {
    ensureOptions(opts, {"id", "action", "target"}, {"id", "action", "target"});
    i64 targetId = readInt(opts, "target", 1, 999);
    if (targetId == id) {
        throw CommandError("TARGET");
    }
    Player* target = nullptr;
    if (registry.lookup(targetId, target) == Status::NotFound) {
        throw CommandError("NOT_FOUND");
    }
    if (!isAlive(*target)) {
        throw CommandError("STATE");
    }
    int damage = actor.atk - target->armor;
    if (damage < 1) {
        damage = 1;
    }
    commit("ACT_FIRE");
    target->hp -= damage;
    int downed = 0;
    if (target->hp <= 0) {
        markDowned(*target);
        downed = 1;
        actor.score += 300;
        actor.kills += 1;
        actor.credits += 40;
    }
    actor.score += static_cast<i64>(damage) * 10;
    actor.credits += static_cast<i64>(damage) * 2;
    ostringstream out;
    out << "OK ACT id=" << id << " action=fire target=" << targetId
        << " damage=" << damage << " target_hp=" << target->hp
        << " downed=" << downed << " tick=" << tick << " score=" << actor.score;
    return out.str();
}

string Operations::act(const Options& opts) {
    ensureOptions(opts, {"id", "action", "target", "amount"}, {"id", "action"});
    i64 id = readInt(opts, "id", 1, 999);
    string action = readChoice(opts, "action", {"fire", "heal", "guard"});
    Player& actor = living(id);
    if (action == "fire") {
        return fire(actor, id, opts);
    }
    ensureOptions(opts, {"id", "action", "amount"}, {"id", "action", "amount"});
    int amount = static_cast<int>(readInt(opts, "amount", 1, 30));
    if (action == "heal") {
        int available = actor.max_hp - actor.hp;
        int healed = amount < available ? amount : available;
        commit("ACT_HEAL");
        actor.hp += healed;
        ostringstream out;
        out << "OK ACT id=" << id << " action=heal amount=" << amount
            << " healed=" << healed << " hp=" << actor.hp << " tick=" << tick;
        return out.str();
    }
    if (amount > 10) {
        throw CommandError("RANGE");
    }
    if (actor.armor + amount > MAX_ARMOR) {
        throw CommandError("LIMIT");
    }
    commit("ACT_GUARD");
    actor.armor += amount;
    ostringstream out;
    out << "OK ACT id=" << id << " action=guard amount=" << amount
        << " armor=" << actor.armor << " tick=" << tick;
    return out.str();
}

string Operations::upgrade(const Options& opts) {
    ensureOptions(opts, {"id", "stat", "amount"}, {"id", "stat", "amount"});
    i64 id = readInt(opts, "id", 1, 999);
    string stat = readChoice(opts, "stat", {"atk", "armor"});
    int amount = static_cast<int>(readInt(opts, "amount", 1, 10));
    Player& actor = living(id);
    i64 cost = static_cast<i64>(amount) * 12;
    if (actor.credits < cost) {
        throw CommandError("FUNDS");
    }
    int ceiling = stat == "atk" ? MAX_ATK : MAX_ARMOR;
    int current = stat == "atk" ? actor.atk : actor.armor;
    if (current + amount > ceiling) {
        throw CommandError("LIMIT");
    }
    commit("UPGRADE");
    actor.credits -= cost;
    int value = 0;
    if (stat == "atk") {
        actor.atk += amount;
        value = actor.atk;
    } else {
        actor.armor += amount;
        value = actor.armor;
    }
    ostringstream out;
    out << "OK UPGRADE id=" << id << " stat=" << stat << " amount=" << amount
        << " value=" << value << " cost=" << cost << " credits=" << actor.credits
        << " tick=" << tick;
    return out.str();
}

string Operations::rollback(const Options& opts) {
    ensureOptions(opts, {"steps"}, {"steps"});
    i64 steps = readInt(opts, "steps", 1, 20);
    JournalFrame frame;
    Status status = journal.rollback(steps, frame);
    if (status == Status::Empty) {
        throw CommandError("EMPTY");
    }
    if (status != Status::Ok) {
        throw CommandError("RANGE");
    }
    registry.restore(frame.roster);
    tick = frame.tick;
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps << " tick=" << tick
        << " players=" << registry.count();
    return out.str();
}
