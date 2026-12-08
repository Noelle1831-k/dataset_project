#include "common.h"

static const char *const FILTER_ALLOWED[] = {"project", "module", "severity", "status"};
static const char *const BOARD_ALLOWED[] = {"project", "module", "severity", "status", "k"};
static const char *const BOARD_REQUIRED[] = {"k"};

StatusCode srch_parse_filters(const Parsed *parsed, bool allow_empty, Filters *filters) {
    StatusCode status;
    memset(filters, 0, sizeof(*filters));
    status = lex_validate(parsed, FILTER_ALLOWED, 4, NULL, 0);
    if (status != ST_OK) return status;
    if (lex_value(parsed, "project") != NULL) {
        status = lex_decode_name(lex_value(parsed, "project"), 20,
                                 filters->project, sizeof(filters->project));
        if (status != ST_OK) return status;
        filters->has_project = true;
    }
    if (lex_value(parsed, "module") != NULL) {
        status = lex_decode_name(lex_value(parsed, "module"), 20,
                                 filters->module, sizeof(filters->module));
        if (status != ST_OK) return status;
        filters->has_module = true;
    }
    if (lex_value(parsed, "severity") != NULL) {
        status = lex_decode_name(lex_value(parsed, "severity"), 10,
                                 filters->severity, sizeof(filters->severity));
        if (status != ST_OK) return status;
        if (!dom_valid_severity(filters->severity)) return ST_BAD_ARG;
        filters->has_severity = true;
    }
    if (lex_value(parsed, "status") != NULL) {
        status = lex_decode_name(lex_value(parsed, "status"), 10,
                                 filters->status, sizeof(filters->status));
        if (status != ST_OK) return status;
        if (!dom_valid_status(filters->status)) return ST_BAD_ARG;
        filters->has_status = true;
    }
    if (!allow_empty && !filters->has_project && !filters->has_module &&
        !filters->has_severity && !filters->has_status) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

bool srch_matches(const ErrorRecord *record, const Filters *filters) {
    if (filters->has_project && strcmp(record->project, filters->project) != 0) return false;
    if (filters->has_module && strcmp(record->module, filters->module) != 0) return false;
    if (filters->has_severity && strcmp(record->severity, filters->severity) != 0) return false;
    if (filters->has_status && strcmp(record->status, filters->status) != 0) return false;
    return true;
}

static int srch_compare(const ErrorRecord *left, const ErrorRecord *right, int64_t tick) {
    int64_t left_score = dom_risk_score(left, tick);
    int64_t right_score = dom_risk_score(right, tick);
    if (left_score != right_score) return left_score > right_score ? -1 : 1;
    if (left->occurrences != right->occurrences) {
        return left->occurrences > right->occurrences ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static void srch_sort(ErrorRecord *records, int count, int64_t tick) {
    int index;
    for (index = 1; index < count; ++index) {
        ErrorRecord key = records[index];
        int slot = index - 1;
        while (slot >= 0 && srch_compare(&records[slot], &key, tick) > 0) {
            records[slot + 1] = records[slot];
            slot -= 1;
        }
        records[slot + 1] = key;
    }
}

static int srch_collect(const Registry *registry, const Filters *filters, ErrorRecord *chosen) {
    int count = 0;
    int index;
    for (index = 0; index < reg_count(registry); ++index) {
        if (srch_matches(&registry->items[index], filters)) {
            chosen[count] = registry->items[index];
            count += 1;
        }
    }
    return count;
}

StatusCode srch_filter(const Registry *registry, const Parsed *parsed) {
    ErrorRecord chosen[LOG_MAX_RECORDS];
    Filters filters;
    StatusCode status = srch_parse_filters(parsed, false, &filters);
    int count;
    int index;
    int64_t tick = reg_tick(registry);
    if (status != ST_OK) return status;
    count = srch_collect(registry, &filters, chosen);
    srch_sort(chosen, count, tick);
    printf("MATCH n=%d\n", count);
    for (index = 0; index < count; ++index) {
        printf("ROW id=%s project=%s module=%s severity=%s status=%s occurrences=%" PRId64
               " score=%" PRId64 "\n", chosen[index].id, chosen[index].project,
               chosen[index].module, chosen[index].severity, chosen[index].status,
               chosen[index].occurrences, dom_risk_score(&chosen[index], tick));
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const Parsed *parsed) {
    ErrorRecord chosen[LOG_MAX_RECORDS];
    Filters filters;
    Parsed subset;
    int64_t top_k;
    int64_t tick;
    int count;
    int limit;
    int index;
    StatusCode status = lex_validate(parsed, BOARD_ALLOWED, 5, BOARD_REQUIRED, 1);
    if (status != ST_OK) return status;
    status = lex_decode_int(lex_value(parsed, "k"), 1, 100, &top_k);
    if (status != ST_OK) return status;
    memset(&subset, 0, sizeof(subset));
    snprintf(subset.command, sizeof(subset.command), "%s", "FILTER");
    for (index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->keys[index], "k") != 0) {
            snprintf(subset.keys[subset.argc], LOG_KEY_LEN, "%s", parsed->keys[index]);
            snprintf(subset.values[subset.argc], LOG_VALUE_LEN, "%s", parsed->values[index]);
            subset.argc += 1;
        }
    }
    status = srch_parse_filters(&subset, true, &filters);
    if (status != ST_OK) return status;
    tick = reg_tick(registry);
    count = srch_collect(registry, &filters, chosen);
    srch_sort(chosen, count, tick);
    printf("COUNT n=%d\n", count);
    limit = count < (int)top_k ? count : (int)top_k;
    for (index = 0; index < limit; ++index) {
        printf("RANK rank=%d id=%s severity=%s score=%" PRId64 "\n",
               index + 1, chosen[index].id, chosen[index].severity,
               dom_risk_score(&chosen[index], tick));
    }
    return ST_OK;
}
