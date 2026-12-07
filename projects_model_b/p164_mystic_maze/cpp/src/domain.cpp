#include "common.hpp"

using namespace std;
using namespace engine;

Hero engine::dom_make_hero(const std::string& hero_id, i64 hp, i64 power, i64 armor, i64 cell) {
    Hero hero;
    hero.id = hero_id;
    hero.hp = hp;
    hero.power = power;
    hero.armor = armor;
    hero.cell = cell;
    hero.kills = 0;
    hero.score = 0;
    hero.moves = 0;
    hero.fallen = false;
    return hero;
}

bool engine::dom_kind_of(const std::string& name, ThreatKind& kind) {
    if (name == "goblin") {
        kind = ThreatKind::Goblin;
        return true;
    }
    if (name == "wraith") {
        kind = ThreatKind::Wraith;
        return true;
    }
    if (name == "golem") {
        kind = ThreatKind::Golem;
        return true;
    }
    return false;
}

const char* engine::dom_status_name(bool fallen) {
    return fallen ? "fallen" : "active";
}

const char* engine::dom_status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "BAD_ARG";
        case Status::Range: return "RANGE";
        case Status::DupId: return "DUP_ID";
        case Status::NoHero: return "NO_HERO";
        case Status::HeroFallen: return "HERO_FALLEN";
        case Status::Wall: return "WALL";
        case Status::Insufficient: return "INSUFFICIENT";
        case Status::NoHistory: return "NO_HISTORY";
        default: return "SYNTAX";
    }
}
