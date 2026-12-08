#include "common.h"

StatusCode ops_register(Registry *reg, JournalLog *journal,
                        const TokenList *tokens, Output *out) {
    if (!lex_token_count(tokens, 6)) {
        out_error(out, "SYNTAX");
        return ST_BAD_ARG;
    }
    const char *id = tokens->parts[1];
    const char *role = tokens->parts[2];
    if (!lex_valid_id(id) || !dom_is_role(role)) {
        out_error(out, "BAD_ARG");
        return ST_BAD_ARG;
    }
    int64_t power = 0;
    int64_t synergy = 0;
    int64_t cost = 0;
    if (!lex_decode_int(tokens->parts[3], 0, MAX_POWER_VALUE, &power)
            || !lex_decode_int(tokens->parts[4], 0, MAX_SYNERGY_VALUE, &synergy)
            || !lex_decode_int(tokens->parts[5], MIN_COST_VALUE, MAX_COST_VALUE, &cost)) {
        out_error(out, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (reg_find(reg, id) != NULL) {
        out_error(out, "DUP_ID");
        return ST_BAD_ARG;
    }
    if (!jrn_record(journal, reg)) {
        out_error(out, "BAD_ARG");
        return ST_EMPTY;
    }
    CharacterClass entry = dom_build(id, role, power, synergy, cost);
    reg_add(reg, &entry);
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "OK REGISTER %s", id);
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, JournalLog *journal,
                      const TokenList *tokens, Output *out) {
    if (!lex_token_count(tokens, 4)) {
        out_error(out, "SYNTAX");
        return ST_BAD_ARG;
    }
    const char *id = tokens->parts[1];
    const char *raw = tokens->parts[3];
    char field[MAX_TOKEN_TEXT];
    lex_lower(tokens->parts[2], field, sizeof(field));
    if (!lex_valid_id(id)) {
        out_error(out, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (strcmp(field, "role") != 0 && strcmp(field, "power") != 0
            && strcmp(field, "synergy") != 0 && strcmp(field, "cost") != 0) {
        out_error(out, "SYNTAX");
        return ST_BAD_ARG;
    }
    CharacterClass *found = reg_find(reg, id);
    if (found == NULL) {
        out_error(out, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    CharacterClass updated = *found;
    char rendered[MAX_TOKEN_TEXT];
    snprintf(rendered, sizeof(rendered), "%s", raw);
    if (strcmp(field, "role") == 0) {
        if (!dom_is_role(raw)) {
            out_error(out, "BAD_ARG");
            return ST_BAD_ARG;
        }
        snprintf(updated.role, sizeof(updated.role), "%s", raw);
    } else {
        int64_t value = 0;
        int64_t low = strcmp(field, "cost") == 0 ? MIN_COST_VALUE : 0;
        int64_t high = strcmp(field, "power") == 0 ? MAX_POWER_VALUE
            : (strcmp(field, "synergy") == 0 ? MAX_SYNERGY_VALUE : MAX_COST_VALUE);
        if (!lex_decode_int(raw, low, high, &value)) {
            out_error(out, "BAD_ARG");
            return ST_BAD_ARG;
        }
        snprintf(rendered, sizeof(rendered), "%" PRId64, value);
        if (strcmp(field, "power") == 0) {
            updated.power = value;
        } else if (strcmp(field, "synergy") == 0) {
            updated.synergy = value;
        } else {
            updated.cost = value;
        }
    }
    if (!jrn_record(journal, reg)) {
        out_error(out, "BAD_ARG");
        return ST_EMPTY;
    }
    reg_replace(reg, &updated);
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "OK UPDATE %s %s %s", id, field, rendered);
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, JournalLog *journal,
                      const TokenList *tokens, Output *out) {
    if (!lex_token_count(tokens, 2)) {
        out_error(out, "SYNTAX");
        return ST_BAD_ARG;
    }
    const char *id = tokens->parts[1];
    if (!lex_valid_id(id)) {
        out_error(out, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (reg_find(reg, id) == NULL) {
        out_error(out, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (!jrn_record(journal, reg)) {
        out_error(out, "BAD_ARG");
        return ST_EMPTY;
    }
    reg_remove(reg, id);
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "OK REMOVE %s", id);
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, JournalLog *journal,
                        const TokenList *tokens, Output *out) {
    if (!lex_token_count(tokens, 2)) {
        out_error(out, "SYNTAX");
        return ST_BAD_ARG;
    }
    int64_t amount = 0;
    if (!lex_decode_int(tokens->parts[1], 1, 1000000, &amount)) {
        out_error(out, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (jrn_depth(journal) == 0) {
        out_error(out, "EMPTY_JOURNAL");
        return ST_EMPTY;
    }
    int applied = jrn_rollback(journal, reg, amount);
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "OK ROLLBACK %d", applied);
    out_add(out, line);
    return ST_OK;
}
