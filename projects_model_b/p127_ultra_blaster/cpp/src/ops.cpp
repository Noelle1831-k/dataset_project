#include "common.hpp"

using namespace std;
using namespace engine;

string OperationEngine::init(const Args &args) {
    noExtraArgs(args, {"callsign", "weapon", "hull", "shield", "energy", "credits"});
    string callsign = stringArg(args, "callsign", "ACE");
    if (!validIdentifier(callsign)) {
        throw LexError("ERR ARG callsign");
    }
    string weapon = choiceArg(args, "weapon", "mk1", {"mk1", "mk2", "mk3"});
    i64 hull = intArg(args, "hull", 100, 1, HULL_CAP);
    i64 shield = intArg(args, "shield", 100, 0, SHIELD_CAP);
    i64 energy = intArg(args, "energy", 100, 0, ENERGY_CAP);
    i64 credits = intArg(args, "credits", 100, 0, 1000);
    world = buildWorld(callsign, weapon, hull, shield, energy, credits);
    registry.reset();
    journal.clear();
    active = true;
    ostringstream out;
    out << "OK INIT callsign=" << callsign << " weapon=" << weapon << " hull=" << hull
        << " shield=" << shield << " energy=" << energy << " credits=" << credits
        << " total=0";
    return out.str();
}

string OperationEngine::deploy(const Args &args) {
    if (!active) {
        throw LexError("ERR STATE");
    }
    noExtraArgs(args, {"id", "hull", "threat", "bounty"});
    string id = stringArg(args, "id", "E1");
    if (!validIdentifier(id)) {
        throw LexError("ERR ARG id");
    }
    i64 hull = intArg(args, "hull", 40, 1, 1000);
    i64 threat = intArg(args, "threat", 1, 0, 5);
    i64 bounty = intArg(args, "bounty", 10, 0, 500);
    if (registry.contains(id)) {
        throw LexError("ERR EXISTS");
    }
    journal.record(world, registry.ordered());
    registry.add(buildEnemy(id, hull, threat, bounty));
    ostringstream out;
    out << "OK DEPLOY id=" << id << " hull=" << hull << " threat=" << threat
        << " bounty=" << bounty << " total=" << registry.size();
    return out.str();
}

string OperationEngine::fire(const Args &args) {
    if (!active) {
        throw LexError("ERR STATE");
    }
    if (world.gameover) {
        throw LexError("ERR STATE");
    }
    noExtraArgs(args, {"target", "power"});
    string target = stringArg(args, "target", "");
    if (!validIdentifier(target)) {
        throw LexError("ERR ARG target");
    }
    i64 power = intArg(args, "power", 1, 1, 9);
    Enemy *enemy = registry.get(target);
    if (enemy == nullptr) {
        throw LexError("ERR NOTFOUND");
    }
    if (enemy->hull <= 0) {
        throw LexError("ERR TARGET");
    }
    i64 cost = power * 4;
    if (world.energy < cost) {
        throw LexError("ERR ENERGY");
    }
    i64 damage = power * weaponFactor(world.weapon);
    journal.record(world, registry.ordered());
    i64 before = enemy->hull;
    enemy->hull = max<i64>(0, before - damage);
    i64 destroyed = before > 0 && enemy->hull == 0 ? 1 : 0;
    if (destroyed == 1) {
        world.score += enemy->bounty + enemy->threat * 5;
        world.credits += enemy->bounty;
    }
    world.energy -= cost;
    ostringstream out;
    out << "OK FIRE id=" << target << " damage=" << damage << " hull=" << enemy->hull
        << " destroyed=" << destroyed << " score=" << world.score
        << " energy=" << world.energy << " credits=" << world.credits;
    return out.str();
}

string OperationEngine::boost(const Args &args) {
    if (!active) {
        throw LexError("ERR STATE");
    }
    if (world.gameover) {
        throw LexError("ERR STATE");
    }
    noExtraArgs(args, {"kind", "amount"});
    string kind = choiceArg(args, "kind", "shield", {"shield", "energy", "hull"});
    i64 amount = intArg(args, "amount", 10, 1, 100);
    i64 cost = kind == "hull" ? amount * 2 : amount;
    i64 cap = kind == "hull" ? HULL_CAP : SHIELD_CAP;
    i64 current = kind == "hull" ? world.hull : (kind == "shield" ? world.shield : world.energy);
    if (current + amount > cap) {
        throw LexError("ERR CAP");
    }
    if (world.credits < cost) {
        throw LexError("ERR CREDITS");
    }
    journal.record(world, registry.ordered());
    if (kind == "hull") {
        world.hull += amount;
    } else if (kind == "shield") {
        world.shield += amount;
    } else {
        world.energy += amount;
    }
    world.credits -= cost;
    ostringstream out;
    out << "OK BOOST kind=" << kind << " hull=" << world.hull << " shield=" << world.shield
        << " energy=" << world.energy << " credits=" << world.credits;
    return out.str();
}

string OperationEngine::step(const Args &args) {
    if (!active) {
        throw LexError("ERR STATE");
    }
    if (world.gameover) {
        throw LexError("ERR STATE");
    }
    noExtraArgs(args, {"ticks"});
    i64 ticks = intArg(args, "ticks", 1, 1, 20);
    journal.record(world, registry.ordered());
    i64 totalDamage = 0;
    vector<Enemy> enemies = registry.ordered();
    for (i64 turn = 0; turn < ticks; turn += 1) {
        world.tick += 1;
        world.energy = min<i64>(ENERGY_CAP, world.energy + 2);
        for (const Enemy &enemy : enemies) {
            if (enemy.hull <= 0) {
                continue;
            }
            i64 raw = enemy.threat * 2;
            totalDamage += raw;
            DamageResult result = absorbDamage(world.shield, world.hull, raw);
            world.shield = result.shield;
            world.hull = result.hull;
        }
        if (world.hull <= 0) {
            world.gameover = true;
        }
    }
    ostringstream out;
    out << "OK STEP ticks=" << ticks << " tick=" << world.tick << " damage=" << totalDamage
        << " hull=" << world.hull << " shield=" << world.shield << " energy=" << world.energy
        << " credits=" << world.credits << " gameover=" << (world.gameover ? 1 : 0);
    return out.str();
}

string OperationEngine::undo(const Args &args) {
    if (!active) {
        throw LexError("ERR STATE");
    }
    noExtraArgs(args, {"count"});
    i64 count = intArg(args, "count", 1, 1, 10);
    vector<Enemy> enemies;
    World restored;
    if (!journal.rollback(count, restored, enemies)) {
        throw LexError("ERR UNDO");
    }
    world = restored;
    registry.restore(enemies);
    ostringstream out;
    out << "OK UNDO count=" << count << " tick=" << world.tick
        << " total=" << registry.size() << " score=" << world.score;
    return out.str();
}
