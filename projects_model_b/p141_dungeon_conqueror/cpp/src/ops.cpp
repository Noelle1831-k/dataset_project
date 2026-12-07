#include "common.hpp"

namespace engine {

namespace {

Outcome fail(Status status, const std::string &code) {
    Outcome out;
    out.status = status;
    out.lines.push_back("ERR " + code);
    return out;
}

std::string okLine(const std::string &text) {
    return "OK " + text;
}

}  // namespace

std::vector<std::string> Engine::withAlert(const Hero &hero, std::vector<std::string> lines) {
    if (hero.hp * 10 < hero.maxhp * 4) {
        lines.push_back("ALERT id=" + num(hero.hid) + " hp=" + num(hero.hp)
                        + " max=" + num(hero.maxhp));
    }
    return lines;
}

Outcome Engine::handleInit(const std::vector<Pair> &pairs) {
    if (!keysAllowed(pairs, {"depth"})) {
        return fail(Status::BadArg, "ARG");
    }
    i64 depth = 10;
    const std::string *raw = lookup(pairs, "depth");
    if (raw != nullptr) {
        Status st = parseInt(*raw, depth);
        if (st != Status::Ok || !inRange(depth, 1, kMaxDepth)) {
            return fail(Status::BadArg, "ARG");
        }
    }
    registry.clear(depth);
    journal.reset(registry.exportFrame());
    started = true;
    Outcome out;
    out.lines.push_back(okLine("INIT depth=" + num(depth) + " seq=0"));
    return out;
}

Outcome Engine::handleRegister(const std::vector<Pair> &pairs) {
    if (!keysRequired(pairs, {"name", "class"}) || !keysAllowed(pairs, {"name", "class"})) {
        return fail(Status::BadArg, "ARG");
    }
    const std::string &name = *lookup(pairs, "name");
    if (name.size() > 16 || name.find('=') != std::string::npos) {
        return fail(Status::BadArg, "ARG");
    }
    for (size_t i = 0; i < name.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(name[i]);
        if (!std::isalnum(ch) && ch != '_' && ch != '-' && ch != '.') {
            return fail(Status::BadArg, "ARG");
        }
    }
    std::string klass;
    if (parseEnum(*lookup(pairs, "class"), klass) != Status::Ok || !isClass(klass)) {
        return fail(Status::BadArg, "ARG");
    }
    if (registry.isFull()) {
        return fail(Status::Limit, "LIMIT");
    }
    Hero *hero = registry.add(name, klass);
    i64 seq = journal.bump(registry.exportFrame());
    Outcome out;
    out.lines.push_back(okLine("REGISTER id=" + num(hero->hid) + " name=" + hero->name
                               + " class=" + hero->klass + " hp=" + num(hero->hp)
                               + " seq=" + num(seq)));
    return out;
}

Outcome Engine::handleExplore(const std::vector<Pair> &pairs) {
    if (!keysRequired(pairs, {"id"}) || !keysAllowed(pairs, {"id", "rooms"})) {
        return fail(Status::BadArg, "ARG");
    }
    i64 hid = 0;
    if (parseInt(*lookup(pairs, "id"), hid) != Status::Ok) {
        return fail(Status::BadArg, "ARG");
    }
    i64 rooms = 1;
    const std::string *rawRooms = lookup(pairs, "rooms");
    if (rawRooms != nullptr) {
        if (parseInt(*rawRooms, rooms) != Status::Ok || !inRange(rooms, 1, 20)) {
            return fail(Status::BadArg, "ARG");
        }
    }
    Hero *hero = registry.get(hid);
    if (hero == nullptr) {
        return fail(Status::NotFound, "NOTFOUND");
    }
    i64 roomYield = ((registry.depth * 7) + (hid * 3) + (rooms * 5)) % 11 + 1;
    i64 steps = std::min(rooms, registry.depth - hero->depth);
    if (steps < 0) {
        steps = 0;
    }
    i64 gold = roomYield * steps;
    hero->depth += steps;
    hero->gold += gold;
    hero->score += 6 * steps;
    hero->hp = clampHp(hero->hp - 2 * steps);
    i64 ambush = 0;
    if (steps > 0 && (hero->depth + hid) % 3 == 0) {
        ambush = 1;
        hero->hp = clampHp(hero->hp - (4 + hero->depth / 2));
        hero->score += 8;
    }
    i64 seq = journal.bump(registry.exportFrame());
    Outcome out;
    out.lines.push_back(okLine("EXPLORE id=" + num(hid) + " depth=" + num(hero->depth)
                               + " rooms=" + num(steps) + " gold=" + num(gold)
                               + " hp=" + num(hero->hp) + " ambush=" + num(ambush)
                               + " seq=" + num(seq)));
    out.lines = withAlert(*hero, out.lines);
    return out;
}

Outcome Engine::handleFight(const std::vector<Pair> &pairs) {
    if (!keysRequired(pairs, {"id"}) || !keysAllowed(pairs, {"id", "power"})) {
        return fail(Status::BadArg, "ARG");
    }
    i64 hid = 0;
    if (parseInt(*lookup(pairs, "id"), hid) != Status::Ok) {
        return fail(Status::BadArg, "ARG");
    }
    i64 power = 0;
    const std::string *rawPower = lookup(pairs, "power");
    if (rawPower != nullptr) {
        if (parseInt(*rawPower, power) != Status::Ok || !inRange(power, 0, 99)) {
            return fail(Status::BadArg, "ARG");
        }
    }
    Hero *hero = registry.get(hid);
    if (hero == nullptr) {
        return fail(Status::NotFound, "NOTFOUND");
    }
    i64 monster = monsterPower(hero->depth, hid);
    i64 attack = attackValue(*hero, power);
    std::string result = "LOSS";
    if (attack >= monster) {
        result = "WIN";
        hero->gold += 5 + hero->depth * 2;
        hero->score += 20 + hero->depth * 3;
        hero->hp = clampHp(hero->hp - monster / 6);
    } else {
        hero->score += 5;
        hero->hp = clampHp(hero->hp - monster / 3);
    }
    i64 seq = journal.bump(registry.exportFrame());
    Outcome out;
    out.lines.push_back(okLine("FIGHT id=" + num(hid) + " result=" + result
                               + " attack=" + num(attack) + " monster=" + num(monster)
                               + " gold=" + num(hero->gold) + " hp=" + num(hero->hp)
                               + " seq=" + num(seq)));
    out.lines = withAlert(*hero, out.lines);
    return out;
}

Outcome Engine::handleLoot(const std::vector<Pair> &pairs) {
    if (!keysRequired(pairs, {"id"}) || !keysAllowed(pairs, {"id", "amount"})) {
        return fail(Status::BadArg, "ARG");
    }
    i64 hid = 0;
    if (parseInt(*lookup(pairs, "id"), hid) != Status::Ok) {
        return fail(Status::BadArg, "ARG");
    }
    i64 amount = 0;
    const std::string *rawAmount = lookup(pairs, "amount");
    if (rawAmount != nullptr) {
        if (parseInt(*rawAmount, amount) != Status::Ok || !inRange(amount, 0, 500)) {
            return fail(Status::BadArg, "ARG");
        }
    }
    Hero *hero = registry.get(hid);
    if (hero == nullptr) {
        return fail(Status::NotFound, "NOTFOUND");
    }
    i64 cap = registry.depth * 10 + 5;
    i64 award = amount <= cap ? amount : cap;
    hero->gold += award;
    hero->score += award / 2;
    i64 seq = journal.bump(registry.exportFrame());
    Outcome out;
    out.lines.push_back(okLine("LOOT id=" + num(hid) + " amount=" + num(award)
                               + " gold=" + num(hero->gold) + " seq=" + num(seq)));
    return out;
}

Outcome Engine::handleRollback(const std::vector<Pair> &pairs) {
    if (!keysRequired(pairs, {"to"}) || !keysAllowed(pairs, {"to"})) {
        return fail(Status::BadArg, "ARG");
    }
    i64 target = 0;
    if (parseInt(*lookup(pairs, "to"), target) != Status::Ok
        || !inRange(target, 0, journal.seq)) {
        return fail(Status::BadArg, "ARG");
    }
    const Frame *frame = journal.restore(target);
    if (frame == nullptr) {
        return fail(Status::BadArg, "ARG");
    }
    registry.loadFrame(*frame);
    Outcome out;
    out.lines.push_back(okLine("ROLLBACK to=" + num(target) + " seq=" + num(target)));
    return out;
}

Outcome Engine::handleReport(const std::vector<Pair> &pairs) {
    const std::string *rawMode = lookup(pairs, "mode");
    std::string mode;
    if (rawMode == nullptr || parseEnum(*rawMode, mode) != Status::Ok) {
        return fail(Status::BadArg, "ARG");
    }
    if (mode == "STATE" && keysAllowed(pairs, {"mode"})) {
        return renderState(registry, journal.seq);
    }
    if (mode == "COUNT" && keysAllowed(pairs, {"mode"})) {
        return renderCount(registry, journal.seq);
    }
    if (mode == "STATS" && keysAllowed(pairs, {"mode"})) {
        return renderStats(registry);
    }
    if (mode == "BOARD" && keysAllowed(pairs, {"mode", "k"})) {
        return renderBoard(registry, pairs);
    }
    if (mode == "FILTER" && keysAllowed(pairs, {"mode", "class", "min_gold", "limit", "sort"})) {
        return renderFilter(registry, pairs);
    }
    return fail(Status::BadArg, "ARG");
}

Outcome Engine::apply(const std::string &verb, const std::vector<Pair> &pairs) {
    if (verb == "INIT") {
        return handleInit(pairs);
    }
    if (!started) {
        return fail(Status::State, "STATE");
    }
    if (verb == "REGISTER") {
        return handleRegister(pairs);
    }
    if (verb == "EXPLORE") {
        return handleExplore(pairs);
    }
    if (verb == "FIGHT") {
        return handleFight(pairs);
    }
    if (verb == "LOOT") {
        return handleLoot(pairs);
    }
    if (verb == "ROLLBACK") {
        return handleRollback(pairs);
    }
    if (verb == "REPORT") {
        return handleReport(pairs);
    }
    return fail(Status::Syntax, "SYNTAX");
}

}  // namespace engine
