#include "common.h"

static const char *REG_KEYS[] = {"id", "name", "speed", "flow", "occ"};
static const char *UPD_KEYS[] = {"id", "speed", "flow", "occ"};
static const char *DEL_KEYS[] = {"id"};
static const char *RBC_KEYS[] = {"steps"};

StatusCode ops_register(Registry *reg, Journal *journal, const ParsedLine *line,
                        LineBuf *out) {
    char id[SEG_ID_CAP];
    char name[SEG_NAME_CAP];
    int64_t speed;
    int64_t flow;
    int64_t occ;
    StatusCode status = lex_ensure(line, REG_KEYS, 5);
    if (status != ST_OK) return status;
    status = lex_id(line, "id", id, sizeof(id));
    if (status != ST_OK) return status;
    status = lex_name(line, name, sizeof(name));
    if (status != ST_OK) return status;
    status = lex_int(line, "speed", 0, true, 0, 200, &speed);
    if (status != ST_OK) return status;
    status = lex_int(line, "flow", 0, true, 0, 10000, &flow);
    if (status != ST_OK) return status;
    status = lex_int(line, "occ", 0, true, 0, 10000, &occ);
    if (status != ST_OK) return status;
    Segment segment;
    status = dom_build(id, name, speed, flow, occ, &segment);
    if (status != ST_OK) return status;
    status = reg_add(reg, &segment);
    if (status != ST_OK) return status;
    status = jrn_record(journal, "REGISTER", &segment);
    if (status != ST_OK) return status;
    met_action(out, "REGISTER", &segment);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const ParsedLine *line,
                      LineBuf *out) {
    char id[SEG_ID_CAP];
    int64_t speed;
    int64_t flow;
    int64_t occ;
    StatusCode status = lex_ensure(line, UPD_KEYS, 4);
    if (status != ST_OK) return status;
    status = lex_id(line, "id", id, sizeof(id));
    if (status != ST_OK) return status;
    status = lex_int(line, "speed", 0, true, 0, 200, &speed);
    if (status != ST_OK) return status;
    status = lex_int(line, "flow", 0, true, 0, 10000, &flow);
    if (status != ST_OK) return status;
    status = lex_int(line, "occ", 0, true, 0, 10000, &occ);
    if (status != ST_OK) return status;
    const Segment *base = reg_get(reg, id);
    if (base == NULL) return ST_NOT_FOUND;
    Segment old = *base;
    Segment fresh;
    status = dom_update(&old, speed, flow, occ, &fresh);
    if (status != ST_OK) return status;
    reg_restore(reg, &fresh);
    status = jrn_record(journal, "UPDATE", &old);
    if (status != ST_OK) return status;
    met_action(out, "UPDATE", &fresh);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const ParsedLine *line,
                      LineBuf *out) {
    char id[SEG_ID_CAP];
    StatusCode status = lex_ensure(line, DEL_KEYS, 1);
    if (status != ST_OK) return status;
    status = lex_id(line, "id", id, sizeof(id));
    if (status != ST_OK) return status;
    Segment removed;
    status = reg_remove(reg, id, &removed);
    if (status != ST_OK) return status;
    status = jrn_record(journal, "REMOVE", &removed);
    if (status != ST_OK) return status;
    char text[TEXT_CAP];
    snprintf(text, sizeof(text), "OK REMOVE id=%s", id);
    lb_push(out, text);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const ParsedLine *line,
                        LineBuf *out) {
    int64_t steps;
    size_t applied;
    size_t remaining;
    StatusCode status = lex_ensure(line, RBC_KEYS, 1);
    if (status != ST_OK) return status;
    status = lex_int(line, "steps", 0, true, 1, 8, &steps);
    if (status != ST_OK) return status;
    status = jrn_replay(journal, reg, steps, &applied, &remaining);
    if (status != ST_OK) return status;
    char text[TEXT_CAP];
    snprintf(text, sizeof(text), "OK ROLLBACK applied=%zu remaining=%zu",
             applied, remaining);
    lb_push(out, text);
    return ST_OK;
}
