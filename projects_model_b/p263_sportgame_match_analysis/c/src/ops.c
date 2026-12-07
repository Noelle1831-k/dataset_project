#include "common.h"

static const char *const REGISTER_KEYS[] = {"match", "sport", "home", "away"};
static const char *const RECORD_KEYS[] = {"match", "goals", "assists", "minutes"};
static const char *const UPDATE_KEYS[] = {"match", "field", "value", "mode"};
static const char *const REMOVE_KEYS[] = {"match"};

static bool missing_any(const Pairs *pairs, const char *const *keys, int count) {
    for (int i = 0; i < count; i++) {
        if (lex_pair(pairs, keys[i]) == NULL) {
            return true;
        }
    }
    return false;
}

static bool in_bounds(int64_t value, int64_t limit) {
    return value >= 0 && value <= limit;
}

static bool field_lookup(const char *name, FieldId *out) {
    for (int i = 0; i < FIELD_COUNT; i++) {
        if (strcmp(name, dom_field_name((FieldId)i)) == 0) {
            *out = (FieldId)i;
            return true;
        }
    }
    return false;
}

void ops_register(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs) {
    const char *bad = lex_reject_unknown(pairs, REGISTER_KEYS, 4);
    if (bad != NULL) {
        res_error(out, bad);
        return;
    }
    if (missing_any(pairs, REGISTER_KEYS, 4)) {
        res_error(out, "MISSING_FIELD");
        return;
    }
    if (!lex_valid_id(lex_pair(pairs, "match"))) {
        res_error(out, "BAD_ARG");
        return;
    }
    char sport[MAX_TOKEN_LEN + 1];
    char home[MAX_TOKEN_LEN + 1];
    char away[MAX_TOKEN_LEN + 1];
    char id[MAX_ID_LEN + 1];
    lex_normalize_word(lex_pair(pairs, "sport"), sport, sizeof(sport));
    lex_normalize_word(lex_pair(pairs, "home"), home, sizeof(home));
    lex_normalize_word(lex_pair(pairs, "away"), away, sizeof(away));
    if (!lex_valid_word(sport) || !lex_valid_word(home) || !lex_valid_word(away)) {
        res_error(out, "BAD_ARG");
        return;
    }
    lex_normalize_id(lex_pair(pairs, "match"), id, sizeof(id));
    if (reg_has(reg, id)) {
        res_error(out, "DUPLICATE_ID");
        return;
    }
    Snapshot snapshot;
    reg_snapshot(reg, id, &snapshot);
    jrn_push(jrn, &snapshot);
    Match match;
    dom_build(&match, id, sport, home, away);
    if (reg_add(reg, &match) != ST_OK) {
        res_error(out, "BAD_ARG");
        return;
    }
    res_line(out, "OK REGISTERED %s sport=%s home=%s away=%s", id, sport, home, away);
}

void ops_record(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs) {
    const char *bad = lex_reject_unknown(pairs, RECORD_KEYS, 4);
    if (bad != NULL) {
        res_error(out, bad);
        return;
    }
    if (missing_any(pairs, RECORD_KEYS, 4)) {
        res_error(out, "MISSING_FIELD");
        return;
    }
    if (!lex_valid_id(lex_pair(pairs, "match"))) {
        res_error(out, "BAD_ARG");
        return;
    }
    int64_t values[FIELD_COUNT];
    for (int i = 0; i < FIELD_COUNT; i++) {
        if (!lex_decode_int(lex_pair(pairs, dom_field_name((FieldId)i)), &values[i])) {
            res_error(out, "BAD_INT");
            return;
        }
        if (!in_bounds(values[i], dom_field_limit((FieldId)i))) {
            res_error(out, "RANGE");
            return;
        }
    }
    char id[MAX_ID_LEN + 1];
    lex_normalize_id(lex_pair(pairs, "match"), id, sizeof(id));
    Match *match = reg_get(reg, id);
    if (match == NULL) {
        res_error(out, "NOT_FOUND");
        return;
    }
    if (dom_is_recorded(match)) {
        res_error(out, "STATE_CONFLICT");
        return;
    }
    Snapshot snapshot;
    reg_snapshot(reg, id, &snapshot);
    jrn_push(jrn, &snapshot);
    for (int i = 0; i < FIELD_COUNT; i++) {
        dom_apply(match, (FieldId)i, values[i]);
    }
    res_line(out, "OK RECORDED %s goals=%" PRId64 " assists=%" PRId64
             " minutes=%" PRId64 " score=%" PRId64,
             id, values[FIELD_GOALS], values[FIELD_ASSISTS],
             values[FIELD_MINUTES], dom_score(match));
}

void ops_update(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs) {
    const char *bad = lex_reject_unknown(pairs, UPDATE_KEYS, 4);
    if (bad != NULL) {
        res_error(out, bad);
        return;
    }
    if (missing_any(pairs, UPDATE_KEYS, 3)) {
        res_error(out, "MISSING_FIELD");
        return;
    }
    if (!lex_valid_id(lex_pair(pairs, "match"))) {
        res_error(out, "BAD_ARG");
        return;
    }
    char field_name[MAX_TOKEN_LEN + 1];
    lex_normalize_word(lex_pair(pairs, "field"), field_name, sizeof(field_name));
    FieldId field;
    if (!field_lookup(field_name, &field)) {
        res_error(out, "UNKNOWN_FIELD");
        return;
    }
    int64_t value = 0;
    if (!lex_decode_int(lex_pair(pairs, "value"), &value)) {
        res_error(out, "BAD_INT");
        return;
    }
    char mode[16] = "set";
    const char *raw_mode = lex_pair(pairs, "mode");
    if (raw_mode != NULL) {
        lex_normalize_word(raw_mode, mode, sizeof(mode));
    }
    if (strcmp(mode, "set") != 0 && strcmp(mode, "delta") != 0) {
        res_error(out, "BAD_ARG");
        return;
    }
    char id[MAX_ID_LEN + 1];
    lex_normalize_id(lex_pair(pairs, "match"), id, sizeof(id));
    Match *match = reg_get(reg, id);
    if (match == NULL) {
        res_error(out, "NOT_FOUND");
        return;
    }
    if (!dom_is_recorded(match)) {
        res_error(out, "STATE_CONFLICT");
        return;
    }
    int64_t limit = dom_field_limit(field);
    int64_t current = dom_field_value(match, field);
    int64_t next = strcmp(mode, "delta") == 0 ? current + value : value;
    if (!in_bounds(next, limit)) {
        res_error(out, "RANGE");
        return;
    }
    Snapshot snapshot;
    reg_snapshot(reg, id, &snapshot);
    jrn_push(jrn, &snapshot);
    dom_apply(match, field, next);
    res_line(out, "OK UPDATED %s %s=%" PRId64 " score=%" PRId64,
             id, field_name, next, dom_score(match));
}

void ops_remove(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs) {
    const char *bad = lex_reject_unknown(pairs, REMOVE_KEYS, 1);
    if (bad != NULL) {
        res_error(out, bad);
        return;
    }
    if (missing_any(pairs, REMOVE_KEYS, 1)) {
        res_error(out, "MISSING_FIELD");
        return;
    }
    if (!lex_valid_id(lex_pair(pairs, "match"))) {
        res_error(out, "BAD_ARG");
        return;
    }
    char id[MAX_ID_LEN + 1];
    lex_normalize_id(lex_pair(pairs, "match"), id, sizeof(id));
    if (!reg_has(reg, id)) {
        res_error(out, "NOT_FOUND");
        return;
    }
    Snapshot snapshot;
    reg_snapshot(reg, id, &snapshot);
    jrn_push(jrn, &snapshot);
    if (!reg_remove(reg, id)) {
        res_error(out, "NOT_FOUND");
        return;
    }
    res_line(out, "OK REMOVED %s", id);
}
