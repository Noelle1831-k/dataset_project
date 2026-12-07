#include "common.h"

StatusCode ops_deploy(Registry *reg, Journal *journal, char **args, int nargs) {
    if (nargs != 5) return ST_SYNTAX;
    char ident[NAME_LEN], role[NAME_LEN];
    int64_t hp = 0, fuel = 0, ammo = 0;
    if (!lex_ident(args[0], ident) || !lex_role(args[1], role)
        || !lex_parse_i64(args[2], 1, 120, &hp)
        || !lex_parse_i64(args[3], 0, 100, &fuel)
        || !lex_parse_i64(args[4], 0, 40, &ammo)) return ST_BAD_ARG;
    if (reg_find(reg, ident) != NULL) return ST_DUP;
    Unit unit;
    StatusCode status = dom_build_unit(ident, role, hp, fuel, ammo, &unit);
    if (status != ST_OK) return status;
    jrn_record(journal, reg, "DEPLOY");
    if (!reg_add(reg, &unit)) return ST_DUP;
    reg->operations += 1;
    printf("OK DEPLOY id=%s role=%s hp=%" PRId64 " fuel=%" PRId64 " ammo=%" PRId64
        " score=0 status=%s\n", ident, role, hp, fuel, ammo, unit.status);
    return ST_OK;
}

StatusCode ops_engage(Registry *reg, Journal *journal, char **args, int nargs) {
    if (nargs != 2) return ST_SYNTAX;
    char ident[NAME_LEN];
    int64_t threat = 0;
    if (!lex_ident(args[0], ident) || !lex_parse_i64(args[1], 1, 5, &threat)) {
        return ST_BAD_ARG;
    }
    Unit *unit = reg_find(reg, ident);
    if (unit == NULL) return ST_NOT_FOUND;
    if (strcmp(unit->status, "DOWN") == 0) return ST_DOWN;
    if (unit->fuel < threat) return ST_FUEL;
    if (unit->ammo < 2) return ST_AMMO;
    jrn_record(journal, reg, "ENGAGE");
    int64_t gain = dom_engage(unit, threat);
    reg->sorties += 1;
    reg->operations += 1;
    printf("OK ENGAGE id=%s threat=%" PRId64 " gain=%" PRId64 " score=%" PRId64
        " hp=%" PRId64 " fuel=%" PRId64 " ammo=%" PRId64 " status=%s\n",
        ident, threat, gain, unit->score, unit->hp, unit->fuel, unit->ammo,
        unit->status);
    return ST_OK;
}

StatusCode ops_supply(Registry *reg, Journal *journal, char **args, int nargs) {
    if (nargs != 3) return ST_SYNTAX;
    char ident[NAME_LEN];
    int64_t fuel = 0, ammo = 0;
    if (!lex_ident(args[0], ident) || !lex_parse_i64(args[1], 0, 100, &fuel)
        || !lex_parse_i64(args[2], 0, 40, &ammo)) return ST_BAD_ARG;
    if (fuel == 0 && ammo == 0) return ST_BAD_ARG;
    Unit *unit = reg_find(reg, ident);
    if (unit == NULL) return ST_NOT_FOUND;
    if (strcmp(unit->status, "DOWN") == 0) return ST_DOWN;
    jrn_record(journal, reg, "SUPPLY");
    dom_supply(unit, fuel, ammo);
    reg->operations += 1;
    printf("OK SUPPLY id=%s fuel=%" PRId64 " ammo=%" PRId64 " status=%s\n",
        ident, unit->fuel, unit->ammo, unit->status);
    return ST_OK;
}
