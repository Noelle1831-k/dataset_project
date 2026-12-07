#include "common.h"

static const char *const INIT_KEYS[] = {
    "rows", "cols", "budget", "limit", "goal_r", "goal_c"
};
static const char *const ADD_KEYS[] = {
    "id", "team", "r", "c", "power", "cost"
};
static const char *const MOVE_KEYS[] = {"id", "dr", "dc"};

void ops_init(OperationEngine *engine)
{
    engine->world = dom_default_world();
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(OperationEngine *engine)
{
    jrn_free(&engine->journal);
}

void ops_snapshot(const OperationEngine *engine, Snapshot *out)
{
    out->world = engine->world;
    out->count = reg_snapshot(&engine->registry, out->units);
}

void ops_restore(OperationEngine *engine, const Snapshot *snapshot)
{
    engine->world = snapshot->world;
    reg_restore(&engine->registry, snapshot->units, snapshot->count);
}

void ops_initialize(OperationEngine *engine, const Parsed *parsed,
                    Response *response)
{
    int64_t rows = 5, cols = 5, budget = 100, limit = 10;
    int64_t goal_r = 0, goal_c = 0;
    int64_t value = 0;
    Snapshot root;

    if (lex_check_allowed(parsed, INIT_KEYS, 6) != NULL) {
        res_error(response, "ARG");
        return;
    }
    if (lex_has(parsed, "rows") && !lex_parse_int(lex_get(parsed, "rows"), 0, 1000000000, &rows)) {
        res_error(response, "ARG");
        return;
    }
    if (lex_has(parsed, "cols") && !lex_parse_int(lex_get(parsed, "cols"), 0, 1000000000, &cols)) {
        res_error(response, "ARG");
        return;
    }
    if (lex_has(parsed, "budget") && !lex_parse_int(lex_get(parsed, "budget"), 0, 1000000000, &budget)) {
        res_error(response, "ARG");
        return;
    }
    if (lex_has(parsed, "limit") && !lex_parse_int(lex_get(parsed, "limit"), 0, 1000000000, &value)) {
        res_error(response, "ARG");
        return;
    }
    if (lex_has(parsed, "limit")) {
        limit = value;
    }
    if (lex_has(parsed, "goal_r") && !lex_parse_int(lex_get(parsed, "goal_r"), 0, 1000000000, &goal_r)) {
        res_error(response, "ARG");
        return;
    }
    if (lex_has(parsed, "goal_c") && !lex_parse_int(lex_get(parsed, "goal_c"), 0, 1000000000, &goal_c)) {
        res_error(response, "ARG");
        return;
    }
    if (rows < 1 || cols < 1 || rows > 20 || cols > 20 || limit > 100000 ||
        goal_r >= rows || goal_c >= cols) {
        res_error(response, "ARG");
        return;
    }
    engine->world = dom_default_world();
    engine->world.rows = rows;
    engine->world.cols = cols;
    engine->world.budget = budget;
    engine->world.limit = limit;
    engine->world.goal_r = goal_r;
    engine->world.goal_c = goal_c;
    engine->world.energy = budget;
    engine->world.tick = 0;
    engine->world.ready = true;
    reg_clear(&engine->registry);
    ops_snapshot(engine, &root);
    jrn_reset(&engine->journal, &root);
    res_add(response, "INIT %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64,
            rows, cols, goal_r, goal_c, budget);
}

void ops_add(OperationEngine *engine, const Parsed *parsed, Response *response)
{
    char uid[ID_CAP];
    char team[TEAM_CAP];
    int64_t r, c, power, cost;
    Unit unit;

    if (!engine->world.ready) {
        res_error(response, "INIT");
        return;
    }
    if (lex_check_required(parsed, ADD_KEYS, 6) != NULL ||
        lex_check_allowed(parsed, ADD_KEYS, 6) != NULL) {
        res_error(response, "ARG");
        return;
    }
    if (!lex_parse_word(lex_get(parsed, "id"), uid, sizeof(uid)) ||
        !lex_parse_team(lex_get(parsed, "team"), team, sizeof(team)) ||
        !lex_parse_int(lex_get(parsed, "r"), 0, 19, &r) ||
        !lex_parse_int(lex_get(parsed, "c"), 0, 19, &c) ||
        !lex_parse_int(lex_get(parsed, "power"), 0, 10000, &power) ||
        !lex_parse_int(lex_get(parsed, "cost"), 0, 1000, &cost)) {
        res_error(response, "ARG");
        return;
    }
    if (!dom_in_bounds(&engine->world, r, c)) {
        res_error(response, "BOUNDS");
        return;
    }
    if (reg_get_const(&engine->registry, uid) != NULL) {
        res_error(response, "DUP");
        return;
    }
    if (reg_count(&engine->registry) >= MAX_UNITS) {
        res_error(response, "FULL");
        return;
    }
    if (reg_occupied(&engine->registry, r, c, "")) {
        res_error(response, "OCCUPIED");
        return;
    }
    memset(&unit, 0, sizeof(unit));
    snprintf(unit.uid, sizeof(unit.uid), "%s", uid);
    snprintf(unit.team, sizeof(unit.team), "%s", team);
    unit.r = r;
    unit.c = c;
    unit.power = power;
    unit.cost = cost;
    if (dom_validate_unit(&unit) != ST_OK || !reg_add(&engine->registry, &unit)) {
        res_error(response, "ARG");
        return;
    }
    {
        Snapshot snap;
        ops_snapshot(engine, &snap);
        if (!jrn_record(&engine->journal, &snap)) {
            res_error(response, "FULL");
            return;
        }
    }
    res_add(response, "ADD %s %s %" PRId64 " %" PRId64 " %" PRId64,
            uid, team, r, c, power);
}

void ops_move(OperationEngine *engine, const Parsed *parsed, Response *response)
{
    char uid[ID_CAP];
    int64_t dr, dc;
    int64_t nr, nc;
    Unit *unit;

    if (!engine->world.ready) {
        res_error(response, "INIT");
        return;
    }
    if (lex_check_required(parsed, MOVE_KEYS, 3) != NULL ||
        lex_check_allowed(parsed, MOVE_KEYS, 3) != NULL) {
        res_error(response, "ARG");
        return;
    }
    if (!lex_parse_word(lex_get(parsed, "id"), uid, sizeof(uid)) ||
        !lex_parse_int(lex_get(parsed, "dr"), -3, 3, &dr) ||
        !lex_parse_int(lex_get(parsed, "dc"), -3, 3, &dc) ||
        (dr == 0 && dc == 0)) {
        res_error(response, "ARG");
        return;
    }
    unit = reg_get(&engine->registry, uid);
    if (unit == NULL) {
        res_error(response, "NOTFOUND");
        return;
    }
    if (engine->world.tick >= engine->world.limit) {
        res_error(response, "LIMIT");
        return;
    }
    if (engine->world.energy < unit->cost) {
        res_error(response, "ENERGY");
        return;
    }
    nr = unit->r + dr;
    nc = unit->c + dc;
    if (!dom_in_bounds(&engine->world, nr, nc)) {
        res_error(response, "BOUNDS");
        return;
    }
    if (reg_occupied(&engine->registry, nr, nc, uid)) {
        res_error(response, "OCCUPIED");
        return;
    }
    unit->r = nr;
    unit->c = nc;
    unit->moves += 1;
    engine->world.energy -= unit->cost;
    engine->world.tick += 1;
    if (engine->world.claimed_by[0] == '\0' &&
        nr == engine->world.goal_r && nc == engine->world.goal_c) {
        snprintf(engine->world.claimed_by, sizeof(engine->world.claimed_by), "%s", uid);
        snprintf(engine->world.claimed_team, sizeof(engine->world.claimed_team), "%s", unit->team);
        unit->claimed = 1;
    }
    {
        Snapshot snap;
        ops_snapshot(engine, &snap);
        if (!jrn_record(&engine->journal, &snap)) {
            res_error(response, "FULL");
            return;
        }
    }
    res_add(response, "MOVE %s %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64,
            uid, nr, nc, engine->world.energy, unit->claimed);
}

void ops_undo(OperationEngine *engine, const Parsed *parsed, Response *response)
{
    const char *n_text;
    int64_t parsed_steps;
    size_t steps;
    Snapshot restored;
    const char *undo_error;

    if (!engine->world.ready) {
        res_error(response, "INIT");
        return;
    }
    if (lex_check_allowed(parsed, (const char *const[]){"n"}, 1) != NULL) {
        res_error(response, "ARG");
        return;
    }
    n_text = lex_get(parsed, "n");
    if (n_text == NULL) {
        n_text = "1";
    }
    if (!lex_parse_int(n_text, 1, 64, &parsed_steps)) {
        res_error(response, "ARG");
        return;
    }
    steps = (size_t)parsed_steps;
    undo_error = jrn_undo(&engine->journal, steps, &restored);
    if (undo_error != NULL) {
        res_error(response, undo_error);
        return;
    }
    ops_restore(engine, &restored);
    res_add(response, "UNDO %" PRId64 " %" PRId64, engine->world.tick, parsed_steps);
}
