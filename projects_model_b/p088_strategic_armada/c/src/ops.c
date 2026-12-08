#include "common.h"

void ops_init(Engine *engine, Registry *registry, Journal *journal) {
    engine->reg = registry; engine->jrn = journal;
    engine->funds = START_FUNDS; engine->fuel = START_FUEL; engine->turn = 0;
}

void ops_capture(const Engine *engine, SavedState *out) {
    out->count = reg_count(engine->reg);
    reg_export(engine->reg, out->ships);
    out->funds = engine->funds; out->fuel = engine->fuel; out->turn = engine->turn;
}

void ops_restore(Engine *engine, const SavedState *state) {
    reg_import(engine->reg, state->ships, state->count);
    engine->funds = state->funds; engine->fuel = state->fuel; engine->turn = state->turn;
}

static StatusCode save_checkpoint(Engine *engine) {
    SavedState state;
    ops_capture(engine, &state);
    return jrn_record(engine->jrn, &state) ? ST_OK : ST_LIMIT;
}

static void lowercase(char *text) {
    for (size_t i = 0; text[i] != '\0'; ++i) text[i] = (char)tolower((unsigned char)text[i]);
}

StatusCode ops_register(Engine *engine, const TokenList *args) {
    StatusCode status = lex_require_arity(args, 5);
    if (status != ST_OK) return status;
    char ident[16];
    status = lex_parse_identifier(args->items[0], ident);
    if (status != ST_OK) return status;
    char cls[16];
    snprintf(cls, sizeof(cls), "%s", args->items[1]);
    lowercase(cls);
    int64_t attack, shield, speed;
    if ((status = lex_parse_int(args->items[2], 0, 300, &attack)) != ST_OK) return status;
    if ((status = lex_parse_int(args->items[3], 0, 300, &shield)) != ST_OK) return status;
    if ((status = lex_parse_int(args->items[4], 1, 80, &speed)) != ST_OK) return status;
    Ship ship;
    if ((status = dom_make_ship(ident, cls, attack, shield, speed, &ship)) != ST_OK) return status;
    int64_t cost = dom_registration_cost(ship.cls, ship.attack, ship.shield, ship.speed);
    if (cost > engine->funds) return ST_FUNDS;
    if ((status = save_checkpoint(engine)) != ST_OK) return status;
    status = reg_add(engine->reg, &ship);
    if (status != ST_OK) return status;
    engine->funds -= cost; engine->turn++;
    printf("OK REGISTER %s %" PRId64 "\n", ship.ident, engine->funds);
    return ST_OK;
}

StatusCode ops_upgrade(Engine *engine, const TokenList *args) {
    StatusCode status = lex_require_arity(args, 3);
    if (status != ST_OK) return status;
    char ident[16];
    if ((status = lex_parse_identifier(args->items[0], ident)) != ST_OK) return status;
    Ship *ship = NULL;
    if ((status = reg_lookup(engine->reg, ident, &ship)) != ST_OK) return status;
    if (ship->status == SHIP_DESTROYED) return ST_STATE;
    char stat[16];
    snprintf(stat, sizeof(stat), "%s", args->items[1]);
    lowercase(stat);
    int64_t delta, value;
    if ((status = lex_parse_int(args->items[2], 1, 99, &delta)) != ST_OK) return status;
    if ((status = dom_upgrade_value(ship, stat, delta, &value)) != ST_OK) return status;
    int64_t cost = dom_upgrade_cost(ship, stat, delta);
    if (cost > engine->funds) return ST_FUNDS;
    if ((status = save_checkpoint(engine)) != ST_OK) return status;
    if (strcmp(stat, "attack") == 0) ship->attack = value;
    else if (strcmp(stat, "shield") == 0) ship->shield = value;
    else ship->speed = value;
    engine->funds -= cost; engine->turn++;
    printf("OK UPGRADE %s %s %" PRId64 " %" PRId64 "\n", ident, stat, value, engine->funds);
    return ST_OK;
}

StatusCode ops_deploy(Engine *engine, const TokenList *args) {
    StatusCode status = lex_require_arity(args, 3);
    if (status != ST_OK) return status;
    char ident[16];
    if ((status = lex_parse_identifier(args->items[0], ident)) != ST_OK) return status;
    Ship *ship = NULL;
    if ((status = reg_lookup(engine->reg, ident, &ship)) != ST_OK) return status;
    int64_t sector, threat;
    if ((status = lex_parse_int(args->items[1], 1, 12, &sector)) != ST_OK) return status;
    if ((status = lex_parse_int(args->items[2], 0, 5, &threat)) != ST_OK) return status;
    if (ship->status != SHIP_READY) return ST_STATE;
    int64_t cost = ship->speed * 3 + threat * 10;
    if (cost > engine->fuel) return ST_FUEL;
    if ((status = save_checkpoint(engine)) != ST_OK) return status;
    ship->status = SHIP_DEPLOYED; ship->sector = sector; ship->threat = threat;
    engine->fuel -= cost; engine->turn++;
    printf("OK DEPLOY %s %" PRId64 " %" PRId64 "\n", ship->ident, sector, engine->fuel);
    return ST_OK;
}

StatusCode ops_engage(Engine *engine, const TokenList *args) {
    StatusCode status = lex_require_arity(args, 2);
    if (status != ST_OK) return status;
    char attacker_id[16], target_id[16];
    if ((status = lex_parse_identifier(args->items[0], attacker_id)) != ST_OK) return status;
    if ((status = lex_parse_identifier(args->items[1], target_id)) != ST_OK) return status;
    Ship *attacker = NULL, *target = NULL;
    if ((status = reg_lookup(engine->reg, attacker_id, &attacker)) != ST_OK) return status;
    if ((status = reg_lookup(engine->reg, target_id, &target)) != ST_OK) return status;
    if (strcmp(attacker->ident, target->ident) == 0 || attacker->status != SHIP_DEPLOYED ||
        target->status != SHIP_DEPLOYED || attacker->sector != target->sector) return ST_STATE;
    if ((status = save_checkpoint(engine)) != ST_OK) return status;
    int64_t attack_score = attacker->attack * 100 + attacker->speed * 10 + attacker->threat * 50;
    int64_t defense = target->shield * 70 + target->speed * 10 + dom_class_factor(target->cls) * 20;
    int64_t raw = attack_score - defense;
    int64_t damage = raw <= 0 ? 1 : (raw + 99) / 100;
    int64_t counter_raw = target->attack * 60 + target->speed * 10 - attacker->shield * 40;
    int64_t counter = counter_raw <= 0 ? 0 : (counter_raw + 199) / 200;
    target->hull -= damage; attacker->hull -= counter;
    if (target->hull <= 0) {
        target->hull = 0; target->status = SHIP_DESTROYED; target->sector = 0; target->threat = 0;
        engine->funds += dom_class_factor(target->cls) * 100;
    }
    if (attacker->hull <= 0) {
        attacker->hull = 0; attacker->status = SHIP_DESTROYED; attacker->sector = 0; attacker->threat = 0;
    }
    if (target->status == SHIP_DESTROYED) attacker->kills++;
    engine->turn++;
    printf("OK ENGAGE %s %s dmg=%" PRId64 " counter=%" PRId64 " targetHull=%" PRId64
           " attackerHull=%" PRId64 " funds=%" PRId64 "\n",
           attacker->ident, target->ident, damage, counter, target->hull, attacker->hull, engine->funds);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const TokenList *args) {
    StatusCode status = lex_require_arity(args, 1);
    if (status != ST_OK) return status;
    int64_t steps;
    if ((status = lex_parse_int(args->items[0], 1, 20, &steps)) != ST_OK) return status;
    if (jrn_size(engine->jrn) == 0) return ST_EMPTY;
    SavedState restored;
    int64_t actual = jrn_rewind(engine->jrn, steps, &restored);
    ops_restore(engine, &restored);
    printf("OK ROLLBACK %" PRId64 " turn=%" PRId64 " ships=%d\n", actual, engine->turn, reg_count(engine->reg));
    return ST_OK;
}
