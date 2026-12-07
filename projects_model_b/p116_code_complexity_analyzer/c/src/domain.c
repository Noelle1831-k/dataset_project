#include "common.h"

int64_t dom_score(const Record *record) {
    return 120 * record->cyclomatic + 90 * record->nesting +
           record->duplication / 25 + record->loc / 10;
}

const char *dom_risk(const Record *record) {
    int64_t score = dom_score(record);
    if (score >= 4000) return "CRITICAL";
    if (score >= 2500) return "HIGH";
    if (score >= 1200) return "MEDIUM";
    return "LOW";
}

void dom_suggestions(const Record *record, char *out, size_t cap) {
    bool any = false;
    out[0] = '\0';
    if (record->cyclomatic >= 15) {
        snprintf(out + strlen(out), cap - strlen(out), "REDUCE_BRANCHING");
        any = true;
    }
    if (record->nesting >= 5) {
        snprintf(out + strlen(out), cap - strlen(out), "%sFLATTEN_NESTING",
                 any ? "|" : "");
        any = true;
    }
    if (record->duplication >= 2000) {
        snprintf(out + strlen(out), cap - strlen(out), "%sEXTRACT_DUPLICATE",
                 any ? "|" : "");
        any = true;
    }
    if (record->loc >= 200) {
        snprintf(out + strlen(out), cap - strlen(out), "%sSPLIT_FUNCTION",
                 any ? "|" : "");
        any = true;
    }
    if (!any) snprintf(out, cap, "NONE");
}

bool dom_range(const char *key, int64_t *low, int64_t *high) {
    if (strcmp(key, "cyclomatic") == 0) { *low = 1; *high = 1000; return true; }
    if (strcmp(key, "nesting") == 0) { *low = 0; *high = 50; return true; }
    if (strcmp(key, "duplication") == 0) { *low = 0; *high = 10000; return true; }
    if (strcmp(key, "loc") == 0) { *low = 1; *high = 100000; return true; }
    return false;
}

static bool dom_assign(Record *record, const char *key, int64_t value) {
    if (strcmp(key, "cyclomatic") == 0) record->cyclomatic = value;
    else if (strcmp(key, "nesting") == 0) record->nesting = value;
    else if (strcmp(key, "duplication") == 0) record->duplication = value;
    else if (strcmp(key, "loc") == 0) record->loc = value;
    else return false;
    return true;
}

StatusCode dom_build(const ParseResult *parsed, Record *record) {
    static const char *required[] = {"cyclomatic", "nesting", "duplication", "loc"};
    const Field *ident = lex_find(parsed, "id");
    if (ident == NULL || !lex_identifier(ident->value)) return ST_BAD_ARG;
    memset(record, 0, sizeof(*record));
    snprintf(record->ident, sizeof(record->ident), "%s", ident->value);
    for (size_t index = 0; index < 4; ++index) {
        const Field *field = lex_find(parsed, required[index]);
        if (field == NULL) return ST_BAD_ARG;
        int64_t low = 0, high = 0, value = 0;
        dom_range(required[index], &low, &high);
        StatusCode status = lex_int(field->value, low, high, &value);
        if (status != ST_OK) return status;
        dom_assign(record, required[index], value);
    }
    return ST_OK;
}

StatusCode dom_apply(Record *record, const ParseResult *parsed, int *changed) {
    int count = 0;
    for (size_t index = 0; index < parsed->nfields; ++index) {
        const char *key = parsed->fields[index].key;
        if (strcmp(key, "id") == 0) continue;
        int64_t low = 0, high = 0, value = 0;
        if (!dom_range(key, &low, &high)) return ST_BAD_ARG;
        StatusCode status = lex_int(parsed->fields[index].value, low, high, &value);
        if (status != ST_OK) return status;
        dom_assign(record, key, value);
        count += 1;
    }
    if (count == 0) return ST_BAD_ARG;
    record->revisions += 1;
    *changed = count;
    return ST_OK;
}
