#include "common.hpp"

using namespace std;
using namespace engine;

uint32_t engine::ops_checksum(const string& text) {
    uint32_t value = 2166136261u;
    for (char raw : text) {
        unsigned char byte = static_cast<unsigned char>(raw);
        value ^= byte;
        value *= 16777619u;
    }
    return value;
}

i64 engine::ops_hit_chance(const Combatant& attacker, const Combatant& target,
                           const string& weapon, const string& distance) {
    i64 weaponMod = weapon == "revolver" ? 400 : (weapon == "shotgun" ? 900 : 1000);
    if (weapon == "shotgun") {
        weaponMod += distance == "near" ? 900 : (distance == "mid" ? 0 : -900);
    }
    i64 chanceMod = distance == "near" ? 0 : (distance == "mid" ? -1200 : -2400);
    i64 chance = attacker.acc + chanceMod + weaponMod - dom_defense(target.role) * 50;
    return max<i64>(0, min<i64>(10000, chance));
}

i64 engine::ops_shot_damage(const Combatant& attacker, const Combatant& target,
                            const string& weapon, const string& distance) {
    i64 base = weapon == "revolver" ? 18 : (weapon == "shotgun" ? 30 : 24);
    i64 dist = distance == "near" ? 4 : (distance == "mid" ? 0 : -4);
    i64 raw = base + dist - dom_defense(target.role) + min<i64>(6, attacker.kills);
    return max<i64>(1, raw);
}

Combatant engine::ops_register(Registry& registry, Journal& journal,
                               const map<string, string>& args) {
    Combatant entity = dom_build(args);
    if (registry.get(entity.ident) != nullptr) {
        throw DomainError("DUP");
    }
    journal.record("REGISTER", registry.snapshot());
    registry.add(entity);
    return entity;
}

EngageResult engine::ops_engage(Registry& registry, Journal& journal,
                                const map<string, string>& args) {
    Combatant& attacker = registry.require(dom_read_text(args, "id"));
    Combatant& target = registry.require(dom_read_text(args, "target"));
    if (attacker.ident == target.ident) {
        throw DomainError("SELF");
    }
    if (attacker.status == "down" || target.status == "down") {
        throw DomainError("DOWN");
    }
    string weapon = dom_norm_weapon(dom_read_text(args, "weapon"));
    string distance = dom_lower(dom_read_text(args, "distance"));
    if (distance != "near" && distance != "mid" && distance != "far") {
        throw DomainError("ARG");
    }
    i64 shots = lex_parse_int(dom_read_text(args, "shots"), 1, 6);
    if (attacker.ammo < shots) {
        throw DomainError("AMMO");
    }
    journal.record("ENGAGE", registry.snapshot());
    attacker.ammo -= shots;
    i64 chance = ops_hit_chance(attacker, target, weapon, distance);
    i64 hits = 0;
    i64 damage = 0;
    for (i64 index = 0; index < shots; ++index) {
        string material = attacker.ident + "|" + target.ident + "|"
            + to_string(index) + "|" + to_string(attacker.ammo);
        i64 roll = static_cast<i64>(ops_checksum(material) % 10000u);
        if (roll < chance) {
            i64 dealt = ops_shot_damage(attacker, target, weapon, distance);
            target.hp = max<i64>(0, target.hp - dealt);
            ++hits;
            damage += dealt;
        }
    }
    if (target.hp == 0 && target.status == "up") {
        target.status = "down";
        ++attacker.kills;
        attacker.bounty += target.bounty;
    }
    EngageResult result;
    result.attacker = attacker.ident;
    result.target = target.ident;
    result.shots = shots;
    result.hits = hits;
    result.damage = damage;
    result.targetHp = target.hp;
    result.status = target.status;
    return result;
}

UpdateResult engine::ops_update(Registry& registry, Journal& journal,
                                const map<string, string>& args) {
    Combatant& entity = registry.require(dom_read_text(args, "id"));
    if (entity.status == "down") {
        throw DomainError("DOWN");
    }
    string field = dom_lower(dom_read_text(args, "field"));
    string raw = dom_read_text(args, "value");
    string value;
    if (field == "hp") {
        value = to_string(lex_parse_int(raw, 1, HP_MAX));
    } else if (field == "ammo") {
        value = to_string(lex_parse_int(raw, 0, AMMO_MAX));
    } else if (field == "acc") {
        value = to_string(lex_parse_int(raw, 0, ACC_MAX));
    } else if (field == "bounty") {
        value = to_string(lex_parse_int(raw, 0, BOUNTY_MAX));
    } else if (field == "weapon") {
        value = dom_norm_weapon(raw);
    } else if (field == "role") {
        value = dom_norm_role(raw);
    } else {
        throw DomainError("ARG");
    }
    journal.record("UPDATE", registry.snapshot());
    if (field == "hp") entity.hp = stoll(value);
    if (field == "ammo") entity.ammo = stoll(value);
    if (field == "acc") entity.acc = stoll(value);
    if (field == "bounty") entity.bounty = stoll(value);
    if (field == "weapon") entity.weapon = value;
    if (field == "role") entity.role = value;
    UpdateResult result;
    result.ident = entity.ident;
    result.field = field;
    result.value = value;
    return result;
}

string engine::ops_remove(Registry& registry, Journal& journal,
                          const map<string, string>& args) {
    string ident = dom_read_text(args, "id");
    registry.require(ident);
    journal.record("REMOVE", registry.snapshot());
    Combatant removed = registry.remove(ident);
    return removed.ident;
}
