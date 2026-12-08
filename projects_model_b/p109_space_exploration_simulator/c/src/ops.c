#include "common.h"

StatusCode ops_register(Registry *reg, Journal *journal, int argc,
                        char **argv, char *out, size_t cap) {
    if (argc != 6) {
        return ST_BAD_ARG;
    }
    if (!lex_parse_id(argv[1])) {
        return ST_SYNTAX;
    }
    PlanetKind kind;
    if (!lex_parse_kind(argv[2], &kind)) {
        return ST_SYNTAX;
    }
    int values[3];
    for (int index = 0; index < 3; index++) {
        ParsedInt parsed = lex_parse_int(argv[index + 3], 0, 100);
        if (!parsed.ok) {
            return parsed.error;
        }
        values[index] = parsed.value;
    }
    if (reg_find(reg, argv[1]) != NULL) {
        return ST_EXISTS;
    }
    Planet planet = dom_make_planet(argv[1], kind, values[0], values[1], values[2]);
    if (!reg_add(reg, &planet)) {
        return ST_CAPACITY;
    }
    jrn_record(journal, reg);
    snprintf(out, cap, "OK REGISTER %s %s", planet.id, dom_status(&planet));
    return ST_OK;
}

StatusCode ops_upgrade(Registry *reg, Journal *journal, int argc,
                       char **argv, char *out, size_t cap) {
    if (argc != 4) {
        return ST_BAD_ARG;
    }
    if (!lex_parse_id(argv[1])) {
        return ST_SYNTAX;
    }
    FieldId field;
    if (!lex_parse_field(argv[2], &field) || field == FLD_SCORE) {
        return ST_SYNTAX;
    }
    ParsedInt amount = lex_parse_int(argv[3], 1, 20);
    if (!amount.ok) {
        return amount.error;
    }
    Planet *planet = reg_find(reg, argv[1]);
    if (planet == NULL) {
        return ST_NOT_FOUND;
    }
    int proposed = 0;
    if (!dom_upgrade(planet, field, amount.value, &proposed)) {
        return ST_RANGE;
    }
    dom_assign(planet, field, proposed);
    jrn_record(journal, reg);
    snprintf(out, cap, "OK UPGRADE %s %s %d %s", planet->id, argv[2],
             proposed, dom_status(planet));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, int argc,
                      char **argv, char *out, size_t cap) {
    if (argc != 2) {
        return ST_BAD_ARG;
    }
    if (!lex_parse_id(argv[1])) {
        return ST_SYNTAX;
    }
    if (!reg_remove(reg, argv[1])) {
        return ST_NOT_FOUND;
    }
    jrn_record(journal, reg);
    snprintf(out, cap, "OK REMOVE %s", argv[1]);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, int argc,
                        char **argv, char *out, size_t cap) {
    if (argc != 2) {
        return ST_BAD_ARG;
    }
    ParsedInt steps = lex_parse_int(argv[1], 1, 1000);
    if (!steps.ok) {
        return steps.error;
    }
    int restored = jrn_rollback(journal, reg, steps.value);
    if (restored < 0) {
        return ST_HISTORY;
    }
    snprintf(out, cap, "OK ROLLBACK %d %d", steps.value, restored);
    return ST_OK;
}
