#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Status require_live(Registry& registry, const Command& command, Hero*& hero) {
    Status status = lex_require(command, {"id"});
    if (status != Status::Ok) {
        return status;
    }
    string hero_id;
    status = lex_parse_id(*lex_find(command, "id"), hero_id);
    if (status != Status::Ok) {
        return status;
    }
    hero = registry.find(hero_id);
    if (hero == nullptr) {
        return Status::NoHero;
    }
    if (hero->fallen) {
        return Status::HeroFallen;
    }
    return Status::Ok;
}

}  // namespace

Status engine::ops_register(Registry& registry, Journal& journal, const Command& command, string& line) {
    Status status = lex_require(command, {"id", "hp", "power", "armor"});
    if (status != Status::Ok) {
        return status;
    }
    status = lex_reject_extra(command, {"id", "hp", "power", "armor", "cell"});
    if (status != Status::Ok) {
        return status;
    }
    string hero_id;
    status = lex_parse_id(*lex_find(command, "id"), hero_id);
    if (status != Status::Ok) {
        return status;
    }
    if (registry.has(hero_id)) {
        return Status::DupId;
    }
    i64 hp = 0;
    i64 power = 0;
    i64 armor = 0;
    i64 cell = 0;
    status = lex_parse_uint(*lex_find(command, "hp"), 1, 999, hp);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_parse_uint(*lex_find(command, "power"), 1, 999, power);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_parse_uint(*lex_find(command, "armor"), 0, 999, armor);
    if (status != Status::Ok) {
        return status;
    }
    if (lex_find(command, "cell") != nullptr) {
        status = lex_parse_uint(*lex_find(command, "cell"), 0, 99, cell);
        if (status != Status::Ok) {
            return status;
        }
    }
    journal.record("REGISTER", registry.snapshot());
    registry.heroes.push_back(dom_make_hero(hero_id, hp, power, armor, cell));
    line = "OK REGISTER id=" + hero_id + " cell=" + to_string(cell) + " hp=" + to_string(hp);
    return Status::Ok;
}

Status engine::ops_move(Registry& registry, Journal& journal, const Command& command, string& line) {
    Status status = lex_require(command, {"id", "dir", "steps"});
    if (status != Status::Ok) {
        return status;
    }
    status = lex_reject_extra(command, {"id", "dir", "steps"});
    if (status != Status::Ok) {
        return status;
    }
    Hero* hero = nullptr;
    status = require_live(registry, command, hero);
    if (status != Status::Ok) {
        return status;
    }
    string direction;
    for (char ch : *lex_find(command, "dir")) {
        direction.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    if (direction != "N" && direction != "S" && direction != "E" && direction != "W") {
        return Status::BadArg;
    }
    i64 steps = 0;
    status = lex_parse_uint(*lex_find(command, "steps"), 1, 9, steps);
    if (status != Status::Ok) {
        return status;
    }
    i64 floor = hero->cell / kGrid;
    i64 room = hero->cell % kGrid;
    if (direction == "N") {
        floor -= steps;
    } else if (direction == "S") {
        floor += steps;
    } else if (direction == "W") {
        room -= steps;
    } else {
        room += steps;
    }
    if (floor < 0 || floor >= kGrid || room < 0 || room >= kGrid) {
        return Status::Wall;
    }
    journal.record("MOVE", registry.snapshot());
    hero->cell = floor * kGrid + room;
    hero->moves += 1;
    line = "OK MOVE id=" + hero->id + " cell=" + to_string(hero->cell) +
           " floor=" + to_string(floor) + " room=" + to_string(room);
    return Status::Ok;
}

Status engine::ops_engage(Registry& registry, Journal& journal, const Command& command, string& line) {
    Status status = lex_require(command, {"id", "threat", "kind"});
    if (status != Status::Ok) {
        return status;
    }
    status = lex_reject_extra(command, {"id", "threat", "kind"});
    if (status != Status::Ok) {
        return status;
    }
    Hero* hero = nullptr;
    status = require_live(registry, command, hero);
    if (status != Status::Ok) {
        return status;
    }
    i64 threat = 0;
    status = lex_parse_uint(*lex_find(command, "threat"), 1, 99, threat);
    if (status != Status::Ok) {
        return status;
    }
    string kind_name = *lex_find(command, "kind");
    for (char& ch : kind_name) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    ThreatKind kind = ThreatKind::Goblin;
    if (!dom_kind_of(kind_name, kind)) {
        return Status::BadArg;
    }
    i64 mult_bp = 10000;
    if (kind == ThreatKind::Wraith) {
        mult_bp = 12500;
    } else if (kind == ThreatKind::Golem) {
        mult_bp = 15000;
    }
    i64 damage = threat * mult_bp / 10000 - hero->armor;
    if (damage < 1) {
        damage = 1;
    }
    journal.record("ENGAGE", registry.snapshot());
    hero->hp -= damage;
    if (hero->hp < 0) {
        hero->hp = 0;
    }
    hero->kills += 1;
    hero->score += threat * 10 + hero->power;
    if (hero->hp == 0) {
        hero->fallen = true;
    }
    line = "OK ENGAGE id=" + hero->id + " damage=" + to_string(damage) +
           " hp=" + to_string(hero->hp) + " kills=" + to_string(hero->kills) +
           " score=" + to_string(hero->score) + " status=" + dom_status_name(hero->fallen);
    return Status::Ok;
}

Status engine::ops_upgrade(Registry& registry, Journal& journal, const Command& command, string& line) {
    Status status = lex_require(command, {"id", "power", "armor"});
    if (status != Status::Ok) {
        return status;
    }
    status = lex_reject_extra(command, {"id", "power", "armor"});
    if (status != Status::Ok) {
        return status;
    }
    Hero* hero = nullptr;
    status = require_live(registry, command, hero);
    if (status != Status::Ok) {
        return status;
    }
    i64 power_delta = 0;
    i64 armor_delta = 0;
    status = lex_parse_uint(*lex_find(command, "power"), 0, 50, power_delta);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_parse_uint(*lex_find(command, "armor"), 0, 50, armor_delta);
    if (status != Status::Ok) {
        return status;
    }
    if (power_delta + armor_delta < 1) {
        return Status::BadArg;
    }
    i64 cost = power_delta * 3 + armor_delta * 2;
    if (hero->score < cost) {
        return Status::Insufficient;
    }
    journal.record("UPGRADE", registry.snapshot());
    hero->power = min<i64>(999, hero->power + power_delta);
    hero->armor = min<i64>(999, hero->armor + armor_delta);
    hero->score -= cost;
    line = "OK UPGRADE id=" + hero->id + " power=" + to_string(hero->power) +
           " armor=" + to_string(hero->armor) + " score=" + to_string(hero->score);
    return Status::Ok;
}
