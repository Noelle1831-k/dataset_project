#include "common.h"

static const char *status_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUP: return "DUP";
        case ST_RANGE: return "RANGE";
        case ST_MATH: return "MATH";
        default: return "UNKNOWN";
    }
}

static void upper_copy(char *out, const char *text) {
    size_t index = 0;
    for (; text[index] != '\0' && index < MAX_TOKEN - 1; ++index) {
        out[index] = (char)toupper((unsigned char)text[index]);
    }
    out[index] = '\0';
}

static StatusCode do_set(Registry *reg, Journal *journal, char parts[MAX_PARTS][MAX_TOKEN], int count) {
    if (count != 3 || !lex_is_identifier(parts[1])) return ST_BAD_ARG;
    i64 value = 0;
    if (lex_parse_int(parts[2], &value) != ST_OK) return ST_BAD_ARG;
    jrn_capture(journal, reg);
    reg_set(reg, parts[1], value);
    printf("OK SET name=%s value=%" PRId64 " rev=%" PRId64 "\n", parts[1], value, reg->revision);
    return ST_OK;
}

static StatusCode do_eval(Registry *reg, Journal *journal, char parts[MAX_PARTS][MAX_TOKEN], int count) {
    if (count < 3 || !lex_is_identifier(parts[1])) return ST_BAD_ARG;
    if (reg_calc(reg, parts[1]) != NULL) return ST_DUP;
    char expression[MAX_EXPR];
    size_t length = 0;
    expression[0] = '\0';
    for (int index = 2; index < count; ++index) {
        size_t part = strlen(parts[index]);
        if (length + part + 2 >= sizeof(expression)) return ST_BAD_ARG;
        if (index != 2) expression[length++] = ' ';
        memcpy(expression + length, parts[index], part + 1);
        length += part;
    }
    char normalized[MAX_EXPR];
    i64 value = 0;
    StatusCode status = ops_evaluate(reg, expression, normalized, &value);
    if (status != ST_OK) return status;
    jrn_capture(journal, reg);
    Calculation calc;
    dom_build_calc(parts[1], normalized, value, &calc);
    reg_add(reg, &calc);
    printf("OK EVAL id=%s value=%" PRId64 " band=%s\n", calc.calc_id, calc.value, calc.band);
    return ST_OK;
}

static StatusCode do_filter(Registry *reg, char parts[MAX_PARTS][MAX_TOKEN], int count) {
    FilterCriteria criteria;
    StatusCode status = srch_parse_filters(parts, 1, count, &criteria);
    if (status != ST_OK) return status;
    Calculation selected[MAX_CALCS];
    int used = srch_filter(reg, &criteria, selected, MAX_CALCS);
    char ids[MAX_OUT];
    srch_format_ids(selected, used, ids);
    printf("OK FILTER count=%d ids=%s\n", used, ids);
    return ST_OK;
}

static StatusCode do_leaderboard(Registry *reg, char parts[MAX_PARTS][MAX_TOKEN], int count) {
    if (count != 2) return ST_BAD_ARG;
    i64 limit = 0;
    if (lex_parse_int(parts[1], &limit) != ST_OK) return ST_BAD_ARG;
    Calculation ranked[MAX_CALCS];
    StatusCode status = ST_OK;
    int used = srch_leaderboard(reg, limit, ranked, MAX_CALCS, &status);
    if (status != ST_OK) return status;
    char items[MAX_OUT];
    srch_format_ranked(ranked, used, items);
    printf("OK LEADERBOARD k=%" PRId64 " count=%d items=%s\n", limit, used, items);
    return ST_OK;
}

static StatusCode do_rollback(Registry *reg, Journal *journal, char parts[MAX_PARTS][MAX_TOKEN], int count) {
    if (count != 2) return ST_BAD_ARG;
    i64 steps = 0;
    if (lex_parse_int(parts[1], &steps) != ST_OK) return ST_BAD_ARG;
    i64 restored = 0;
    StatusCode status = jrn_rollback(journal, reg, steps, &restored);
    if (status != ST_OK) return status;
    printf("OK ROLLBACK restored=%" PRId64 " rev=%" PRId64 "\n", restored, reg->revision);
    return ST_OK;
}

static StatusCode dispatch(Registry *reg, Journal *journal, char parts[MAX_PARTS][MAX_TOKEN],
                           int count, bool *stop) {
    char command[MAX_TOKEN];
    upper_copy(command, parts[0]);
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (count != 1) return ST_BAD_ARG;
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "SET") == 0) return do_set(reg, journal, parts, count);
    if (strcmp(command, "EVAL") == 0) return do_eval(reg, journal, parts, count);
    if (strcmp(command, "INSPECT") == 0) {
        if (count != 2 || !lex_is_identifier(parts[1])) return ST_BAD_ARG;
        Calculation *calc = reg_calc(reg, parts[1]);
        if (calc == NULL) return ST_NOT_FOUND;
        printf("OK INSPECT id=%s expr=%s value=%" PRId64 " band=%s\n",
               calc->calc_id, calc->expr, calc->value, calc->band);
        return ST_OK;
    }
    if (strcmp(command, "FILTER") == 0) return do_filter(reg, parts, count);
    if (strcmp(command, "LEADERBOARD") == 0) return do_leaderboard(reg, parts, count);
    if (strcmp(command, "ROLLBACK") == 0) return do_rollback(reg, journal, parts, count);
    if (strcmp(command, "REPORT") == 0) {
        if (count != 1) return ST_BAD_ARG;
        Report report;
        StatusCode status = met_build(reg, &report);
        if (status != ST_OK) return status;
        char output[MAX_EXPR];
        met_render(&report, output);
        printf("%s\n", output);
        return ST_OK;
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char parts[MAX_PARTS][MAX_TOKEN];
        int count = lex_split(line, parts);
        if (count == 0) continue;
        bool stop = false;
        StatusCode status = dispatch(&registry, &journal, parts, count, &stop);
        if (status != ST_OK) printf("ERR %s\n", status_text(status));
        if (stop) break;
    }
    jrn_free(&journal);
    return 0;
}
