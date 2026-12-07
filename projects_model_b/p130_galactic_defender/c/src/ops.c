#include "common.h"

static StatusCode ops_ready(const Engine *engine) {
    return engine->registry.initialized ? ST_OK : ST_NOT_READY;
}

StatusCode ops_init(Engine *engine, const Fields *fields, Output *output) {
    const char *keys[] = {"name"};
    StatusCode status = lex_require_keys(fields, keys, 1);
    if (status != ST_OK) return status;
    if (engine->registry.initialized) return ST_BAD_ARG;
    char galaxy[MAX_ID + 1];
    status = lex_parse_id(lex_field(fields, "name")->value, galaxy, MAX_ID);
    if (status != ST_OK) return status;
    reg_reset(&engine->registry, galaxy);
    jrn_clear(&engine->journal);
    char line[MAX_OUTPUT_LEN];
    snprintf(line, sizeof(line), "OK INIT galaxy=%s pilots=0 sectors=0", galaxy);
    out_add(output, line);
    return ST_OK;
}

StatusCode ops_register(Engine *engine, const Fields *fields, Output *output) {
    StatusCode status = ops_ready(engine);
    if (status != ST_OK) return status;
    const char *keys[] = {"pilot", "ship"};
    status = lex_require_keys(fields, keys, 2);
    if (status != ST_OK) return status;
    char ident[MAX_ID + 1];
    int64_t ship = 0;
    status = lex_parse_id(lex_field(fields, "pilot")->value, ident, MAX_ID);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_field(fields, "ship")->value, 1, 5, &ship);
    if (status != ST_OK) return status;
    if (reg_find_pilot(&engine->registry, ident) != NULL) return ST_DUPLICATE;
    if (engine->registry.pilot_count >= MAX_PILOTS) return ST_BAD_ARG;
    if (!jrn_record(&engine->journal, &engine->registry)) return ST_BAD_ARG;
    Pilot pilot = dom_make_pilot(ident, ship);
    reg_add_pilot(&engine->registry, &pilot);
    char line[MAX_OUTPUT_LEN];
    snprintf(line, sizeof(line),
             "OK REGISTER pilot=%s ship=%" PRId64 " hull=%" PRId64,
             ident, ship, pilot.hull);
    out_add(output, line);
    return ST_OK;
}

StatusCode ops_scan(Engine *engine, const Fields *fields, Output *output) {
    StatusCode status = ops_ready(engine);
    if (status != ST_OK) return status;
    const char *keys[] = {"sector", "threat"};
    status = lex_require_keys(fields, keys, 2);
    if (status != ST_OK) return status;
    char ident[MAX_ID + 1];
    int64_t threat = 0;
    status = lex_parse_id(lex_field(fields, "sector")->value, ident, MAX_ID);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_field(fields, "threat")->value, 0, 300, &threat);
    if (status != ST_OK) return status;
    if (reg_find_sector(&engine->registry, ident) != NULL) return ST_DUPLICATE;
    if (engine->registry.sector_count >= MAX_SECTORS) return ST_BAD_ARG;
    if (!jrn_record(&engine->journal, &engine->registry)) return ST_BAD_ARG;
    Sector sector = dom_make_sector(ident, threat);
    reg_add_sector(&engine->registry, &sector);
    char line[MAX_OUTPUT_LEN];
    snprintf(line, sizeof(line),
             "OK SCAN sector=%s threat=%" PRId64 " integrity=%" PRId64
             " reward=%" PRId64,
             ident, threat, sector.integrity, sector.reward);
    out_add(output, line);
    return ST_OK;
}

StatusCode ops_engage(Engine *engine, const Fields *fields, Output *output) {
    StatusCode status = ops_ready(engine);
    if (status != ST_OK) return status;
    const char *keys[] = {"pilot", "sector", "weapon"};
    status = lex_require_keys(fields, keys, 3);
    if (status != ST_OK) return status;
    char pilot_id[MAX_ID + 1];
    char sector_id[MAX_ID + 1];
    int64_t weapon = 0;
    status = lex_parse_id(lex_field(fields, "pilot")->value, pilot_id, MAX_ID);
    if (status != ST_OK) return status;
    status = lex_parse_id(lex_field(fields, "sector")->value, sector_id, MAX_ID);
    if (status != ST_OK) return status;
    status = lex_parse_int(lex_field(fields, "weapon")->value, 1, 3, &weapon);
    if (status != ST_OK) return status;
    Pilot *pilot = reg_find_pilot(&engine->registry, pilot_id);
    Sector *sector = reg_find_sector(&engine->registry, sector_id);
    if (pilot == NULL || sector == NULL) return ST_NOT_FOUND;
    if (dom_pilot_down(pilot)) return ST_PILOT_DOWN;
    if (sector->status == SECTOR_CLEARED) return ST_SECTOR_CLEARED;
    if (!jrn_record(&engine->journal, &engine->registry)) return ST_BAD_ARG;
    int64_t damage = dom_sector_damage(
        dom_attack_power(pilot->ship, weapon), sector->threat);
    int64_t retaliation = dom_counter_damage(sector->threat, pilot->ship);
    sector->integrity -= damage;
    if (sector->integrity < 0) sector->integrity = 0;
    sector->visits += 1;
    sector->damage += damage;
    pilot->shots += 1;
    pilot->score += damage;
    if (sector->integrity == 0) {
        sector->status = SECTOR_CLEARED;
        pilot->kills += 1;
        pilot->score += sector->reward;
    }
    dom_apply_counter(pilot, retaliation);
    char line[MAX_OUTPUT_LEN];
    snprintf(line, sizeof(line),
             "OK ENGAGE pilot=%s sector=%s damage=%" PRId64
             " retaliation=%" PRId64 " hull=%" PRId64
             " pilot_status=%s sector_integrity=%" PRId64
             " sector_status=%s score=%" PRId64 " kills=%" PRId64,
             pilot_id, sector_id, damage, retaliation, pilot->hull,
             pilot_state_text(pilot->status), sector->integrity,
             sector_state_text(sector->status), pilot->score, pilot->kills);
    out_add(output, line);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Fields *fields, Output *output) {
    StatusCode status = ops_ready(engine);
    if (status != ST_OK) return status;
    const char *keys[] = {"steps"};
    status = lex_require_keys(fields, keys, 1);
    if (status != ST_OK) return status;
    int64_t steps = 0;
    status = lex_parse_int(lex_field(fields, "steps")->value, 1, 12, &steps);
    if (status != ST_OK) return status;
    int64_t restored = 0;
    status = jrn_rollback(&engine->journal, &engine->registry, steps, &restored);
    if (status != ST_OK) return status;
    char line[MAX_OUTPUT_LEN];
    snprintf(line, sizeof(line),
             "OK ROLLBACK steps=%" PRId64 " depth=%zu restored=%" PRId64,
             steps, jrn_depth(&engine->journal), restored);
    out_add(output, line);
    return ST_OK;
}
