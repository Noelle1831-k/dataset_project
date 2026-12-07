#include "common.hpp"

using namespace std;

namespace engine {

static Status ops_ready(const Engine &engine) {
    return engine.registry.initialized ? Status::Ok : Status::NotReady;
}

Status ops_init(Engine &engine, const Fields &fields,
                vector<string> &lines) {
    Status status = lex_require_keys(fields, {"name"});
    if (status != Status::Ok) return status;
    if (engine.registry.initialized) return Status::BadArg;
    string galaxy;
    status = lex_parse_id(fields.at("name"), galaxy);
    if (status != Status::Ok) return status;
    reg_reset(engine.registry, galaxy);
    jrn_clear(engine.journal);
    lines.push_back("OK INIT galaxy=" + galaxy + " pilots=0 sectors=0");
    return Status::Ok;
}

Status ops_register(Engine &engine, const Fields &fields,
                    vector<string> &lines) {
    Status status = ops_ready(engine);
    if (status != Status::Ok) return status;
    status = lex_require_keys(fields, {"pilot", "ship"});
    if (status != Status::Ok) return status;
    string ident;
    i64 ship = 0;
    status = lex_parse_id(fields.at("pilot"), ident);
    if (status != Status::Ok) return status;
    status = lex_parse_int(fields.at("ship"), 1, 5, ship);
    if (status != Status::Ok) return status;
    if (reg_find_pilot(engine.registry, ident) != nullptr) {
        return Status::Duplicate;
    }
    jrn_record(engine.journal, engine.registry);
    Pilot pilot = dom_make_pilot(ident, ship);
    reg_add_pilot(engine.registry, pilot);
    lines.push_back("OK REGISTER pilot=" + ident + " ship=" + to_string(ship) +
                    " hull=" + to_string(pilot.hull));
    return Status::Ok;
}

Status ops_scan(Engine &engine, const Fields &fields,
                vector<string> &lines) {
    Status status = ops_ready(engine);
    if (status != Status::Ok) return status;
    status = lex_require_keys(fields, {"sector", "threat"});
    if (status != Status::Ok) return status;
    string ident;
    i64 threat = 0;
    status = lex_parse_id(fields.at("sector"), ident);
    if (status != Status::Ok) return status;
    status = lex_parse_int(fields.at("threat"), 0, 300, threat);
    if (status != Status::Ok) return status;
    if (reg_find_sector(engine.registry, ident) != nullptr) {
        return Status::Duplicate;
    }
    jrn_record(engine.journal, engine.registry);
    Sector sector = dom_make_sector(ident, threat);
    reg_add_sector(engine.registry, sector);
    lines.push_back("OK SCAN sector=" + ident + " threat=" + to_string(threat) +
                    " integrity=" + to_string(sector.integrity) +
                    " reward=" + to_string(sector.reward));
    return Status::Ok;
}

Status ops_engage(Engine &engine, const Fields &fields,
                  vector<string> &lines) {
    Status status = ops_ready(engine);
    if (status != Status::Ok) return status;
    status = lex_require_keys(fields, {"pilot", "sector", "weapon"});
    if (status != Status::Ok) return status;
    string pilot_id;
    string sector_id;
    i64 weapon = 0;
    status = lex_parse_id(fields.at("pilot"), pilot_id);
    if (status != Status::Ok) return status;
    status = lex_parse_id(fields.at("sector"), sector_id);
    if (status != Status::Ok) return status;
    status = lex_parse_int(fields.at("weapon"), 1, 3, weapon);
    if (status != Status::Ok) return status;
    Pilot *pilot = reg_find_pilot(engine.registry, pilot_id);
    Sector *sector = reg_find_sector(engine.registry, sector_id);
    if (pilot == nullptr || sector == nullptr) return Status::NotFound;
    if (dom_pilot_down(*pilot)) return Status::PilotDown;
    if (sector->status == SectorState::Cleared) return Status::SectorCleared;
    jrn_record(engine.journal, engine.registry);
    i64 damage = dom_sector_damage(dom_attack_power(pilot->ship, weapon),
                                   sector->threat);
    i64 retaliation = dom_counter_damage(sector->threat, pilot->ship);
    sector->integrity = max<i64>(0, sector->integrity - damage);
    sector->visits += 1;
    sector->damage += damage;
    pilot->shots += 1;
    pilot->score += damage;
    if (sector->integrity == 0) {
        sector->status = SectorState::Cleared;
        pilot->kills += 1;
        pilot->score += sector->reward;
    }
    dom_apply_counter(*pilot, retaliation);
    lines.push_back(
        "OK ENGAGE pilot=" + pilot_id + " sector=" + sector_id +
        " damage=" + to_string(damage) +
        " retaliation=" + to_string(retaliation) +
        " hull=" + to_string(pilot->hull) +
        " pilot_status=" + pilot_state_text(pilot->status) +
        " sector_integrity=" + to_string(sector->integrity) +
        " sector_status=" + sector_state_text(sector->status) +
        " score=" + to_string(pilot->score) +
        " kills=" + to_string(pilot->kills));
    return Status::Ok;
}

Status ops_rollback(Engine &engine, const Fields &fields,
                    vector<string> &lines) {
    Status status = ops_ready(engine);
    if (status != Status::Ok) return status;
    status = lex_require_keys(fields, {"steps"});
    if (status != Status::Ok) return status;
    i64 steps = 0;
    status = lex_parse_int(fields.at("steps"), 1, 12, steps);
    if (status != Status::Ok) return status;
    i64 restored = 0;
    status = jrn_rollback(engine.journal, engine.registry, steps, restored);
    if (status != Status::Ok) return status;
    lines.push_back("OK ROLLBACK steps=" + to_string(steps) +
                    " depth=" + to_string(jrn_depth(engine.journal)) +
                    " restored=" + to_string(restored));
    return Status::Ok;
}

}  // namespace engine
