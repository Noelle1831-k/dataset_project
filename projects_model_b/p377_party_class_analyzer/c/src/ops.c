#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "class", "atk", "def", "sup"};
static const char *const UPDATE_KEYS[] = {"id", "field", "value"};
static const char *const REMOVE_KEYS[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"steps"};
static const char *const PARTY_KEYS[] = {"size", "min_atk", "min_sup"};
static const char *const FILTER_KEYS[] = {"class", "role", "min_atk", "max_atk"};

#define REGISTER_COUNT ((int)(sizeof(REGISTER_KEYS) / sizeof(REGISTER_KEYS[0])))
#define UPDATE_COUNT ((int)(sizeof(UPDATE_KEYS) / sizeof(UPDATE_KEYS[0])))
#define REMOVE_COUNT ((int)(sizeof(REMOVE_KEYS) / sizeof(REMOVE_KEYS[0])))
#define ROLLBACK_COUNT ((int)(sizeof(ROLLBACK_KEYS) / sizeof(ROLLBACK_KEYS[0])))
#define PARTY_COUNT ((int)(sizeof(PARTY_KEYS) / sizeof(PARTY_KEYS[0])))
#define FILTER_COUNT ((int)(sizeof(FILTER_KEYS) / sizeof(FILTER_KEYS[0])))

void out_push(OutBuffer *out, const char *text) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    snprintf(out->lines[out->count], OUT_LINE_MAX, "%s", text);
    out->count++;
}

void out_push_error(OutBuffer *out, StatusCode status) {
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "ERR %s", lex_status_code(status));
    out_push(out, buffer);
}

static void ops_lowercase(char *text) {
    for (char *cursor = text; *cursor != '\0'; cursor++) {
        *cursor = (char)tolower((unsigned char)*cursor);
    }
}

static void ops_copy(char *target, size_t size, const char *source) {
    snprintf(target, size, "%s", source);
}

static StatusCode ops_register(Registry *reg, Journal *jrn,
                               char tokens[][LEX_TOKEN_MAX], int ntokens, OutBuffer *out) {
    PairSet pairs;
    StatusCode status = lex_parse_pairs(tokens, ntokens, REGISTER_KEYS, REGISTER_COUNT, &pairs);
    if (status != ST_OK) {
        out_push_error(out, status);
        return status;
    }
    if (pairs.count != REGISTER_COUNT) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    int64_t atk = 0;
    int64_t def = 0;
    int64_t sup = 0;
    if (!lex_decode_int(lex_pair_value(&pairs, "atk"), 0, 100, &atk) ||
        !lex_decode_int(lex_pair_value(&pairs, "def"), 0, 100, &def) ||
        !lex_decode_int(lex_pair_value(&pairs, "sup"), 0, 100, &sup)) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    Member member;
    status = dom_build_member(lex_pair_value(&pairs, "id"), lex_pair_value(&pairs, "class"),
                              atk, def, sup, &member);
    if (status != ST_OK) {
        out_push_error(out, status);
        return status;
    }
    status = reg_add(reg, &member);
    if (status != ST_OK) {
        out_push_error(out, status);
        return status;
    }
    jrn_record(jrn, "REGISTER", NULL, &member);
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "OK REGISTER id=%s total=%" PRId64, member.ident,
             member.atk + member.def + member.sup);
    out_push(out, buffer);
    return ST_OK;
}

static StatusCode ops_update(Registry *reg, Journal *jrn,
                             char tokens[][LEX_TOKEN_MAX], int ntokens, OutBuffer *out) {
    PairSet pairs;
    StatusCode status = lex_parse_pairs(tokens, ntokens, UPDATE_KEYS, UPDATE_COUNT, &pairs);
    if (status != ST_OK) {
        out_push_error(out, status);
        return status;
    }
    if (pairs.count != UPDATE_COUNT) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    char field[MAX_KEY_LEN];
    ops_copy(field, sizeof(field), lex_pair_value(&pairs, "field"));
    ops_lowercase(field);
    if (!dom_valid_field(field)) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    const Member *found = reg_find(reg, lex_pair_value(&pairs, "id"));
    if (found == NULL) {
        out_push_error(out, ST_NOT_FOUND);
        return ST_NOT_FOUND;
    }
    Member current = *found;
    Member updated;
    char label[MAX_VALUE_LEN];
    bool unchanged = false;
    const char *raw = lex_pair_value(&pairs, "value");
    if (strcmp(field, "class") == 0) {
        char klass[8];
        if (!dom_normalize_class(raw, klass, sizeof(klass))) {
            out_push_error(out, ST_BAD_VALUE);
            return ST_BAD_VALUE;
        }
        updated = dom_with_class(&current, klass);
        ops_copy(label, sizeof(label), klass);
        unchanged = strcmp(updated.klass, current.klass) == 0;
    } else {
        int64_t value = 0;
        if (!lex_decode_int(raw, 0, 100, &value)) {
            out_push_error(out, ST_BAD_ARG);
            return ST_BAD_ARG;
        }
        updated = dom_with_number(&current, field, value);
        snprintf(label, sizeof(label), "%" PRId64, value);
        unchanged = dom_number_field(&current, field) == value;
    }
    if (!unchanged) {
        reg_replace(reg, &updated);
        jrn_record(jrn, "UPDATE", &current, &updated);
    }
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "OK UPDATE id=%s field=%s value=%s", current.ident,
             field, label);
    out_push(out, buffer);
    return ST_OK;
}

static StatusCode ops_remove(Registry *reg, Journal *jrn,
                             char tokens[][LEX_TOKEN_MAX], int ntokens, OutBuffer *out) {
    PairSet pairs;
    StatusCode status = lex_parse_pairs(tokens, ntokens, REMOVE_KEYS, REMOVE_COUNT, &pairs);
    if (status != ST_OK) {
        out_push_error(out, status);
        return status;
    }
    if (pairs.count != REMOVE_COUNT) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    Member removed;
    if (!reg_remove(reg, lex_pair_value(&pairs, "id"), &removed)) {
        out_push_error(out, ST_NOT_FOUND);
        return ST_NOT_FOUND;
    }
    jrn_record(jrn, "REMOVE", &removed, NULL);
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "OK REMOVE id=%s total=%d", removed.ident, reg_size(reg));
    out_push(out, buffer);
    return ST_OK;
}

static StatusCode ops_rollback(Registry *reg, Journal *jrn,
                               char tokens[][LEX_TOKEN_MAX], int ntokens, OutBuffer *out) {
    PairSet pairs;
    StatusCode status = lex_parse_pairs(tokens, ntokens, ROLLBACK_KEYS, ROLLBACK_COUNT, &pairs);
    if (status != ST_OK) {
        out_push_error(out, status);
        return status;
    }
    int64_t steps = 1;
    if (lex_has_key(&pairs, "steps")) {
        int64_t decoded = 0;
        if (!lex_decode_int(lex_pair_value(&pairs, "steps"), 1, 64, &decoded)) {
            out_push_error(out, ST_BAD_ARG);
            return ST_BAD_ARG;
        }
        steps = decoded;
    }
    if (jrn_empty(jrn)) {
        out_push_error(out, ST_EMPTY);
        return ST_EMPTY;
    }
    char last[12];
    int done = jrn_undo(jrn, reg, (int)steps, last, sizeof(last));
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "ROLLBACK undone=%d depth=%d last=%s", done,
             jrn_depth(jrn), last);
    out_push(out, buffer);
    return ST_OK;
}

static StatusCode ops_party(Registry *reg, char tokens[][LEX_TOKEN_MAX], int ntokens,
                            OutBuffer *out) {
    PairSet pairs;
    StatusCode status = lex_parse_pairs(tokens, ntokens, PARTY_KEYS, PARTY_COUNT, &pairs);
    if (status != ST_OK) {
        out_push_error(out, status);
        return status;
    }
    if (!lex_has_key(&pairs, "size")) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    int64_t size = 0;
    if (!lex_decode_int(lex_pair_value(&pairs, "size"), 1, MAX_PARTY, &size)) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    int64_t min_atk = 0;
    int64_t min_sup = 0;
    bool has_atk = lex_has_key(&pairs, "min_atk");
    bool has_sup = lex_has_key(&pairs, "min_sup");
    if (has_atk && !lex_decode_int(lex_pair_value(&pairs, "min_atk"), 0, 100, &min_atk)) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (has_sup && !lex_decode_int(lex_pair_value(&pairs, "min_sup"), 0, 100, &min_sup)) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    Member candidates[MAX_MEMBERS];
    int ncand = srch_filter(reg, NULL, NULL, has_atk ? &min_atk : NULL, NULL, candidates,
                            MAX_MEMBERS);
    if (has_sup) {
        Member kept[MAX_MEMBERS];
        int nkept = 0;
        for (int index = 0; index < ncand; index++) {
            if (candidates[index].sup >= min_sup) {
                kept[nkept] = candidates[index];
                nkept++;
            }
        }
        for (int index = 0; index < nkept; index++) {
            candidates[index] = kept[index];
        }
        ncand = nkept;
    }
    char ids[MAX_PARTY][MAX_ID_LEN + 1];
    int id_count = 0;
    int64_t score = 0;
    status = srch_best_party(candidates, ncand, (int)size, ids, &id_count, &score);
    if (status != ST_OK) {
        out_push_error(out, status);
        return status;
    }
    char joined[100];
    size_t used = 0;
    joined[0] = '\0';
    for (int index = 0; index < id_count; index++) {
        if (index > 0) {
            joined[used] = ',';
            used++;
            joined[used] = '\0';
        }
        size_t piece = strlen(ids[index]);
        if (used + piece < sizeof(joined)) {
            memcpy(joined + used, ids[index], piece + 1);
            used += piece;
        }
    }
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "OK PARTY size=%" PRId64 " score=%" PRId64 " ids=%s",
             size, score, joined);
    out_push(out, buffer);
    return ST_OK;
}

static StatusCode ops_filter(Registry *reg, char tokens[][LEX_TOKEN_MAX], int ntokens,
                             OutBuffer *out) {
    PairSet pairs;
    StatusCode status = lex_parse_pairs(tokens, ntokens, FILTER_KEYS, FILTER_COUNT, &pairs);
    if (status != ST_OK) {
        out_push_error(out, status);
        return status;
    }
    char klass[8];
    char role[5];
    bool has_klass = lex_has_key(&pairs, "class");
    bool has_role = lex_has_key(&pairs, "role");
    if (has_klass && !dom_normalize_class(lex_pair_value(&pairs, "class"), klass, sizeof(klass))) {
        out_push_error(out, ST_BAD_VALUE);
        return ST_BAD_VALUE;
    }
    if (has_role) {
        ops_copy(role, sizeof(role), lex_pair_value(&pairs, "role"));
        ops_lowercase(role);
        if (!dom_valid_role(role)) {
            out_push_error(out, ST_BAD_VALUE);
            return ST_BAD_VALUE;
        }
    }
    int64_t low = 0;
    int64_t high = 0;
    bool has_low = lex_has_key(&pairs, "min_atk");
    bool has_high = lex_has_key(&pairs, "max_atk");
    if (has_low && !lex_decode_int(lex_pair_value(&pairs, "min_atk"), 0, 100, &low)) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (has_high && !lex_decode_int(lex_pair_value(&pairs, "max_atk"), 0, 100, &high)) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (has_low && has_high && low > high) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    Member selected[MAX_MEMBERS];
    int count = srch_filter(reg, has_klass ? klass : NULL, has_role ? role : NULL,
                            has_low ? &low : NULL, has_high ? &high : NULL, selected,
                            MAX_MEMBERS);
    char buffer[OUT_LINE_MAX];
    snprintf(buffer, sizeof(buffer), "FILTER count=%d", count);
    out_push(out, buffer);
    for (int index = 0; index < count; index++) {
        char line[OUT_LINE_MAX];
        dom_member_line(&selected[index], line, sizeof(line));
        out_push(out, line);
    }
    return ST_OK;
}

static StatusCode ops_report(Registry *reg, int ntokens, OutBuffer *out) {
    if (ntokens != 0) {
        out_push_error(out, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    char line[OUT_LINE_MAX];
    met_report_line(reg, line, sizeof(line));
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_handle(Registry *reg, Journal *jrn, const char *command,
                      char tokens[][LEX_TOKEN_MAX], int ntokens, OutBuffer *out, bool *stop) {
    *stop = false;
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(reg, jrn, tokens, ntokens, out);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(reg, jrn, tokens, ntokens, out);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(reg, jrn, tokens, ntokens, out);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(reg, jrn, tokens, ntokens, out);
    }
    if (strcmp(command, "PARTY") == 0) {
        return ops_party(reg, tokens, ntokens, out);
    }
    if (strcmp(command, "FILTER") == 0) {
        return ops_filter(reg, tokens, ntokens, out);
    }
    if (strcmp(command, "REPORT") == 0) {
        return ops_report(reg, ntokens, out);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        out_push(out, "BYE");
        *stop = true;
        return ST_OK;
    }
    out_push_error(out, ST_UNKNOWN);
    return ST_UNKNOWN;
}
