#include "common.h"

static int cmp_plan(const void *left, const void *right) {
    const TestCase *a = (const TestCase *)left;
    const TestCase *b = (const TestCase *)right;
    if (a->priority != b->priority) {
        return a->priority < b->priority ? -1 : 1;
    }
    if (a->duration_ms != b->duration_ms) {
        return a->duration_ms < b->duration_ms ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int cmp_rank(const void *left, const void *right) {
    const SuiteRow *a = (const SuiteRow *)left;
    const SuiteRow *b = (const SuiteRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->count != b->count) {
        return a->count > b->count ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

static bool known_key(const char *key) {
    return strcmp(key, "suite") == 0 || strcmp(key, "status") == 0 ||
           strcmp(key, "priority") == 0 || strcmp(key, "min_duration") == 0 ||
           strcmp(key, "max_duration") == 0;
}

static bool duplicate_key(const Filters *filters, const char *key) {
    if (strcmp(key, "suite") == 0) {
        return filters->has_suite;
    }
    if (strcmp(key, "status") == 0) {
        return filters->has_status;
    }
    if (strcmp(key, "priority") == 0) {
        return filters->has_priority;
    }
    if (strcmp(key, "min_duration") == 0) {
        return filters->has_min;
    }
    return filters->has_max;
}

bool srch_parse_filters(char (*tokens)[TOKEN_MAX], int count, Filters *out, char *err) {
    memset(out, 0, sizeof(*out));
    for (int index = 0; index < count; ++index) {
        char *mark = strchr(tokens[index], '=');
        if (mark == NULL || mark == tokens[index]) {
            strcpy(err, "SYNTAX");
            return false;
        }
        *mark = '\0';
        char *key = tokens[index];
        char *value = mark + 1;
        if (!known_key(key)) {
            strcpy(err, "ARG");
            return false;
        }
        if (duplicate_key(out, key)) {
            strcpy(err, "ARG");
            return false;
        }
        if (value[0] == '\0') {
            strcpy(err, "ARG");
            return false;
        }
        if (strcmp(key, "suite") == 0) {
            if (!lex_is_name(value)) {
                strcpy(err, "ARG");
                return false;
            }
            strcpy(out->suite, value);
            out->has_suite = true;
        } else if (strcmp(key, "status") == 0) {
            if (!dom_status_from_token(value, &out->status)) {
                strcpy(err, "ARG");
                return false;
            }
            out->has_status = true;
        } else if (strcmp(key, "priority") == 0) {
            int64_t decoded = 0;
            LexCode code = lex_decode_int(value, 1, 5, &decoded);
            if (code != LEX_OK) {
                strcpy(err, lex_code_name(code));
                return false;
            }
            out->priority = (int)decoded;
            out->has_priority = true;
        } else if (strcmp(key, "min_duration") == 0) {
            LexCode code = lex_decode_int(value, 0, 60000, &out->min_duration);
            if (code != LEX_OK) {
                strcpy(err, lex_code_name(code));
                return false;
            }
            out->has_min = true;
        } else {
            LexCode code = lex_decode_int(value, 0, 60000, &out->max_duration);
            if (code != LEX_OK) {
                strcpy(err, lex_code_name(code));
                return false;
            }
            out->has_max = true;
        }
    }
    return true;
}

bool srch_matches(const TestCase *item, const Filters *filters) {
    if (filters->has_suite && strcmp(item->suite, filters->suite) != 0) {
        return false;
    }
    if (filters->has_status && item->status != filters->status) {
        return false;
    }
    if (filters->has_priority && item->priority != filters->priority) {
        return false;
    }
    if (filters->has_min && item->duration_ms < filters->min_duration) {
        return false;
    }
    if (filters->has_max && item->duration_ms > filters->max_duration) {
        return false;
    }
    return true;
}

int srch_filter(const Registry *reg, const Filters *filters, TestCase *out, int max_items) {
    int total = reg_all_cases(reg, out, max_items);
    int kept = 0;
    for (int index = 0; index < total; ++index) {
        if (srch_matches(&out[index], filters)) {
            out[kept] = out[index];
            kept += 1;
        }
    }
    return kept;
}

void srch_run_plan(TestCase *cases, int count) {
    qsort(cases, (size_t)count, sizeof(TestCase), cmp_plan);
}

int srch_rank_suites(const Registry *reg, SuiteRow *rows, int max_rows) {
    char names[SUITE_ROWS_MAX][NAME_MAX_LEN + 1];
    int suite_count = reg_suite_names(reg, names, max_rows < SUITE_ROWS_MAX ? max_rows : SUITE_ROWS_MAX);
    int total = reg_total(reg);
    TestCase *buffer = (TestCase *)malloc(sizeof(TestCase) * (size_t)(total > 0 ? total : 1));
    int row_count = 0;
    if (buffer == NULL) {
        return 0;
    }
    for (int index = 0; index < suite_count; ++index) {
        int case_count = reg_suite_cases(reg, names[index], buffer, total);
        int64_t total_score = 0;
        for (int probe = 0; probe < case_count; ++probe) {
            total_score += dom_score(&buffer[probe]);
        }
        SuiteRow row;
        strcpy(row.name, names[index]);
        row.count = case_count;
        row.score = total_score / (case_count > 0 ? case_count : 1);
        rows[row_count] = row;
        row_count += 1;
    }
    free(buffer);
    qsort(rows, (size_t)row_count, sizeof(SuiteRow), cmp_rank);
    return row_count;
}
