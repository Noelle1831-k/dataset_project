#include "common.hpp"

namespace engine {

const char *statusCode(Status status) {
    switch (status) {
        case Status::Ok:
            return "OK";
        case Status::BadArg:
            return "BAD_ARG";
        case Status::NotFound:
            return "NOT_FOUND";
        case Status::Empty:
            return "EMPTY";
        case Status::Duplicate:
            return "DUP_ID";
        case Status::Locked:
            return "LOCKED";
        case Status::NotDeployed:
            return "NOT_DEPLOYED";
        case Status::UnknownRifle:
            return "UNKNOWN_RIFLE";
        case Status::Kia:
            return "KIA";
        case Status::UnknownCmd:
            return "UNKNOWN_CMD";
    }
    return "BAD_ARG";
}

const std::unordered_map<std::string, i64> &rifleTable() {
    static const std::unordered_map<std::string, i64> table = {
        {"M24", 100},
        {"AWM", 250},
        {"SR25", 150},
        {"TAC50", 400},
    };
    return table;
}

bool isValidRifle(const std::string &rifle) {
    return rifleTable().find(rifle) != rifleTable().end();
}

i64 rifleBonus(const std::string &rifle) {
    const auto it = rifleTable().find(rifle);
    if (it == rifleTable().end()) {
        return 0;
    }
    return it->second;
}

bool buildOperative(const Fields &fields, const std::string &oid,
                    Operative &out) {
    const std::string *rifle = fields.find("rifle");
    if (rifle == nullptr || !isValidRifle(*rifle)) {
        return false;
    }
    const std::string *skillText = fields.find("skill");
    const std::string *stealthText = fields.find("stealth");
    const std::string *rangeText = fields.find("range");
    if (skillText == nullptr || stealthText == nullptr ||
        rangeText == nullptr) {
        return false;
    }
    i64 skill = 0;
    i64 stealth = 0;
    i64 rng = 0;
    if (!boundedI64(*skillText, MIN_SKILL, MAX_SKILL, skill)) {
        return false;
    }
    if (!boundedI64(*stealthText, MIN_STEALTH, MAX_STEALTH, stealth)) {
        return false;
    }
    if (!boundedI64(*rangeText, MIN_RANGE, MAX_RANGE, rng)) {
        return false;
    }
    out = Operative();
    out.oid = oid;
    out.rifle = *rifle;
    out.skill = skill;
    out.stealth = stealth;
    out.range = rng;
    out.status = STATUS_READY;
    return true;
}

i64 skillComponent(i64 skill) {
    const i64 scaled = skill * 40;
    if (scaled > 4000) {
        return 4000;
    }
    return scaled;
}

i64 rangeComponent(i64 rng) {
    return rng / 25;
}

i64 computePoints(i64 skill, i64 rng, const std::string &rifle) {
    return skillComponent(skill) + rangeComponent(rng) + rifleBonus(rifle);
}

bool engagementIsHit(i64 skill, i64 stealth, i64 operativeRange,
                     i64 distance) {
    const i64 delta = distance - operativeRange;
    const i64 magnitude = delta >= 0 ? delta : -delta;
    const i64 penalty = magnitude / 8;
    const i64 effective = skill - penalty;
    if (effective < 35) {
        return false;
    }
    return stealth >= 20;
}

}  // namespace engine
