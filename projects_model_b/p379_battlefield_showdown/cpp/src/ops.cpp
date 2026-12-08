#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

OpResult OperationEngine::initialize(const string &callsign, Team team,
                                     Weapon weapon, i64 hp, i64 armor) {
    if (registry_.find(callsign) != nullptr) {
        return op_fail(Status::Duplicate);
    }
    Unit unit = domain_create_unit(callsign, team, weapon, hp, armor);
    journal_.capture(registry_, "INIT");
    registry_.add(unit);
    string line = "OK INIT unit=" + unit.callsign + " team="
        + team_name(unit.team) + " weapon=" + weapon_name(unit.weapon)
        + " hp=" + std::to_string(unit.hp) + " armor="
        + std::to_string(unit.armor) + " tick="
        + std::to_string(registry_.tick);
    return op_ok(line);
}

OpResult OperationEngine::engage(const string &attacker_id,
                                 const string &target_id, Tactic tactic) {
    if (registry_.size() == 0) {
        return op_fail(Status::Empty);
    }
    Unit *attacker = registry_.find(attacker_id);
    Unit *target = registry_.find(target_id);
    if (attacker == nullptr || target == nullptr) {
        return op_fail(Status::NotFound);
    }
    if (attacker->callsign == target->callsign) {
        return op_fail(Status::SelfTarget);
    }
    if (attacker->status != UnitStatus::Active
        || target->status != UnitStatus::Active) {
        return op_fail(Status::Inactive);
    }
    if (attacker->team == target->team) {
        return op_fail(Status::SameTeam);
    }
    i64 base = weapon_base(attacker->weapon);
    i64 modifier = tactic_bps(tactic);
    i64 armor_bps = 10000 - target->armor * 100;
    i64 raw = base * modifier / 10000;
    raw = raw * armor_bps / 10000;
    i64 damage = raw > 1 ? raw : 1;
    if (damage > target->hp) {
        damage = target->hp;
    }
    journal_.capture(registry_, "ENGAGE");
    target->hp -= damage;
    attacker->damage += damage;
    if (target->hp == 0) {
        target->status = UnitStatus::Down;
        attacker->kills += 1;
    }
    registry_.bump_tick();
    string line = "HIT attacker=" + attacker->callsign + " target="
        + target->callsign + " tactic=" + tactic_name(tactic) + " damage="
        + std::to_string(damage) + " hp_left=" + std::to_string(target->hp)
        + " status=" + unit_status_name(target->status) + " tick="
        + std::to_string(registry_.tick);
    return op_ok(line);
}

OpResult OperationEngine::secure(const string &callsign,
                                 const string &zone_name) {
    if (registry_.size() == 0) {
        return op_fail(Status::Empty);
    }
    Unit *unit = registry_.find(callsign);
    if (unit == nullptr) {
        return op_fail(Status::NotFound);
    }
    if (unit->status != UnitStatus::Active) {
        return op_fail(Status::Inactive);
    }
    Zone &target_zone = registry_.zone(zone_name);
    i64 rate = weapon_rate(unit->weapon);
    journal_.capture(registry_, "SECURE");
    i64 direction = unit->team == Team::Alpha ? rate : -rate;
    i64 pressure = target_zone.pressure + direction;
    pressure = std::max<i64>(-100, std::min<i64>(100, pressure));
    target_zone.pressure = pressure;
    target_zone.holder = zone_holder(pressure);
    unit->last_zone = zone_name;
    registry_.bump_tick();
    string line = "SECURE unit=" + unit->callsign + " zone=" + zone_name
        + " team=" + team_name(unit->team) + " pressure="
        + std::to_string(pressure) + " holder=" + target_zone.holder
        + " tick=" + std::to_string(registry_.tick);
    return op_ok(line);
}

OpResult OperationEngine::rollback(i64 steps) {
    Snapshot snapshot;
    if (!journal_.replay(steps, snapshot)) {
        return op_fail(Status::Rollback);
    }
    registry_.restore(snapshot);
    string line = "OK ROLLBACK steps=" + std::to_string(steps) + " tick="
        + std::to_string(registry_.tick) + " units="
        + std::to_string(registry_.size());
    return op_ok(line);
}

string OperationEngine::status_line() const {
    i64 zones_alpha = 0;
    i64 zones_beta = 0;
    for (const auto &entry : registry_.zones) {
        if (entry.second.holder == "ALPHA") {
            zones_alpha += 1;
        } else if (entry.second.holder == "BETA") {
            zones_beta += 1;
        }
    }
    return "STATE tick=" + std::to_string(registry_.tick) + " units="
        + std::to_string(registry_.size()) + " active="
        + std::to_string(registry_.active_count()) + " zones_alpha="
        + std::to_string(zones_alpha) + " zones_beta="
        + std::to_string(zones_beta) + " history="
        + std::to_string(journal_.count());
}

}  // namespace engine
