#include "common.h"

static bool ops_decode_sci(const char *token, int64_t *value) {
    char left[TOKEN_LEN + 1];
    char right[TOKEN_LEN + 1];
    if (!lex_split_pair(token, left, sizeof(left), right, sizeof(right))) {
        return false;
    }
    int64_t mantissa = 0;
    int64_t exponent = 0;
    if (!lex_parse_int(left, MANTISSA_LIMIT, &mantissa)) {
        return false;
    }
    if (!lex_parse_int(right, 99, &exponent)) {
        return false;
    }
    return dom_calc_sci(mantissa, exponent, value);
}

static void ops_apply_field(Registry *reg, Record *record, const char *field, int64_t number,
                            const char *text) {
    if (strcmp(field, "name") == 0) {
        reg_rename(reg, record, text);
    } else if (strcmp(field, "kind") == 0) {
        snprintf(record->kind, sizeof(record->kind), "%s", text);
    } else if (strcmp(field, "status") == 0) {
        snprintf(record->status, sizeof(record->status), "%s", text);
    } else {
        record->value = number;
    }
    dom_touch(record);
}

void ops_register(Registry *reg, Journal *journal, char **tokens, int count) {
    if (count < 4) {
        out_err("SYNTAX");
        return;
    }
    const char *name = tokens[1];
    const char *kind = tokens[2];
    if (!lex_valid_name(name)) {
        out_err("BAD_NAME");
        return;
    }
    if (!lex_valid_kind(kind)) {
        out_err("BAD_KIND");
        return;
    }
    if (reg_find(reg, name) != NULL) {
        out_err("DUP_NAME");
        return;
    }
    int64_t value = 0;
    if (strcmp(kind, "CONV") == 0) {
        if (count != 5 || strncmp(tokens[4], "unit=", 5) != 0) {
            out_err("SYNTAX");
            return;
        }
        int64_t amount = 0;
        if (!lex_parse_int(tokens[3], VALUE_LIMIT, &amount)) {
            out_err("BAD_VALUE");
            return;
        }
        if (!dom_calc_unit(amount, tokens[4] + 5, &value)) {
            out_err("BAD_UNIT");
            return;
        }
    } else if (count != 4) {
        out_err("SYNTAX");
        return;
    } else if (strcmp(kind, "SCI") == 0) {
        if (!ops_decode_sci(tokens[3], &value)) {
            out_err("BAD_SCI");
            return;
        }
    } else if (strcmp(kind, "PCT") == 0) {
        int64_t basis = 0;
        if (!lex_parse_uint(tokens[3], BP_LIMIT, &basis)) {
            out_err("BAD_RANGE");
            return;
        }
        dom_calc_pct(basis, &value);
    } else if (!lex_parse_int(tokens[3], VALUE_LIMIT, &value)) {
        out_err("BAD_VALUE");
        return;
    }
    Record record;
    dom_make_record(&record, reg_allocate(reg), name, kind, value);
    if (!reg_insert(reg, &record)) {
        out_err("TOO_MANY");
        return;
    }
    jrn_push(journal, record.rid, false, &record);
    printf("OK REGISTER %" PRId64 " %s %s %" PRId64 "\n", record.rid, record.name, record.kind,
           record.value);
}

void ops_update(Registry *reg, Journal *journal, char **tokens, int count) {
    if (count != 4) {
        out_err("SYNTAX");
        return;
    }
    int64_t rid = 0;
    if (!lex_parse_uint(tokens[1], INT64_C(1000000000), &rid)) {
        out_err("BAD_ARG");
        return;
    }
    Record *record = reg_get(reg, rid);
    if (record == NULL) {
        out_err("NOT_FOUND");
        return;
    }
    if (strcmp(record->status, STATUS_ARCHIVED) == 0) {
        out_err("ALREADY_ARCHIVED");
        return;
    }
    const char *field = tokens[2];
    bool known = strcmp(field, "name") == 0 || strcmp(field, "kind") == 0 ||
                 strcmp(field, "status") == 0 || strcmp(field, "value") == 0;
    if (!known) {
        out_err("BAD_FIELD");
        return;
    }
    const char *text = tokens[3];
    int64_t number = 0;
    if (strcmp(field, "name") == 0) {
        if (!lex_valid_name(text)) {
            out_err("BAD_NAME");
            return;
        }
        if (reg_find(reg, text) != NULL) {
            out_err("DUP_NAME");
            return;
        }
    } else if (strcmp(field, "kind") == 0) {
        if (!lex_valid_kind(text)) {
            out_err("BAD_KIND");
            return;
        }
    } else if (strcmp(field, "status") == 0) {
        if (!dom_is_status(text)) {
            out_err("BAD_ARG");
            return;
        }
    } else if (strchr(text, ':') != NULL) {
        if (!ops_decode_sci(text, &number)) {
            out_err("BAD_VALUE");
            return;
        }
    } else if (!lex_parse_int(text, VALUE_LIMIT, &number)) {
        out_err("BAD_VALUE");
        return;
    }
    Record image = *record;
    ops_apply_field(reg, record, field, number, text);
    jrn_push(journal, record->rid, true, &image);
    if (strcmp(field, "value") == 0) {
        printf("OK UPDATE %" PRId64 " %s %" PRId64 " %" PRId64 "\n", record->rid, field,
               number, record->ops);
    } else {
        printf("OK UPDATE %" PRId64 " %s %s %" PRId64 "\n", record->rid, field, text, record->ops);
    }
}

void ops_remove(Registry *reg, Journal *journal, char **tokens, int count) {
    if (count != 2) {
        out_err("SYNTAX");
        return;
    }
    int64_t rid = 0;
    if (!lex_parse_uint(tokens[1], INT64_C(1000000000), &rid)) {
        out_err("BAD_ARG");
        return;
    }
    Record *record = reg_get(reg, rid);
    if (record == NULL) {
        out_err("NOT_FOUND");
        return;
    }
    if (strcmp(record->status, STATUS_ARCHIVED) == 0) {
        out_err("ALREADY_ARCHIVED");
        return;
    }
    Record image = *record;
    snprintf(record->status, sizeof(record->status), "%s", STATUS_ARCHIVED);
    dom_touch(record);
    jrn_push(journal, rid, true, &image);
    printf("OK REMOVE %" PRId64 " %s\n", rid, record->name);
}

void ops_rollback(Registry *reg, Journal *journal, char **tokens, int count) {
    if (count != 2) {
        out_err("SYNTAX");
        return;
    }
    int64_t amount = 0;
    if (!lex_parse_uint(tokens[1], 64, &amount) || amount < 1) {
        out_err("BAD_ARG");
        return;
    }
    if ((int64_t)jrn_depth(journal) < amount) {
        out_err("NO_HISTORY");
        return;
    }
    for (int64_t step = 0; step < amount; step += 1) {
        const JournalEntry *entry = jrn_pop(journal);
        if (entry == NULL) {
            break;
        }
        if (!entry->existed) {
            reg_drop(reg, entry->rid);
        } else {
            reg_insert(reg, &entry->image);
        }
    }
    printf("OK ROLLBACK %" PRId64 " %d\n", amount, jrn_depth(journal));
}
