#include "common.h"

static const char *FILTER_KEYS[] = {
    "lang", "status", "min", "max", "sort", "order", "limit", NULL
};

static int search_sort_key = 0;
static int search_descending = 0;

static int64_t search_value(const Job *job) {
    if (search_sort_key == 1) {
        return job->quality;
    }
    if (search_sort_key == 2) {
        return job->translated;
    }
    if (search_sort_key == 3) {
        return job->chars;
    }
    return dom_score_of(job);
}

static int search_compare(const void *left, const void *right) {
    const Job *a = (const Job *)left;
    const Job *b = (const Job *)right;
    if (search_sort_key == 0) {
        int compared = strcmp(a->id, b->id);
        return search_descending ? -compared : compared;
    }
    int64_t a_value = search_value(a);
    int64_t b_value = search_value(b);
    if (a_value != b_value) {
        if (search_descending) {
            return a_value > b_value ? -1 : 1;
        }
        return a_value < b_value ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int key_count(const char *const *keys) {
    int count = 0;
    while (keys[count] != NULL) {
        count++;
    }
    return count;
}

StatusCode srch_filter(Registry *registry, const Parsed *parsed, Result *result) {
    if (lex_reject_extra(parsed, FILTER_KEYS, key_count(FILTER_KEYS))) {
        res_fail(result, "ARG");
        return ST_BAD_ARG;
    }
    char lang[3];
    bool has_lang = parsed_get(parsed, "lang") != NULL;
    if (has_lang && !lex_parse_lang(parsed_get(parsed, "lang"), lang)) {
        res_fail(result, "ARG");
        return ST_BAD_ARG;
    }
    const char *status = parsed_get(parsed, "status");
    if (status != NULL && !dom_valid_status(status)) {
        res_fail(result, "ARG");
        return ST_BAD_ARG;
    }
    int64_t low = 0;
    int64_t high = 10000;
    const char *low_text = parsed_get(parsed, "min");
    const char *high_text = parsed_get(parsed, "max");
    if (!lex_parse_uint(low_text == NULL ? "0" : low_text, 10000, &low) ||
        !lex_parse_uint(high_text == NULL ? "10000" : high_text, 10000, &high) ||
        low > high) {
        res_fail(result, "ARG");
        return ST_BAD_ARG;
    }
    const char *sort_text = parsed_get(parsed, "sort");
    if (sort_text == NULL) {
        sort_text = "id";
    }
    if (strcmp(sort_text, "id") == 0) {
        search_sort_key = 0;
    } else if (strcmp(sort_text, "quality") == 0) {
        search_sort_key = 1;
    } else if (strcmp(sort_text, "progress") == 0) {
        search_sort_key = 2;
    } else if (strcmp(sort_text, "chars") == 0) {
        search_sort_key = 3;
    } else if (strcmp(sort_text, "score") == 0) {
        search_sort_key = 4;
    } else {
        res_fail(result, "ARG");
        return ST_BAD_ARG;
    }
    const char *order = parsed_get(parsed, "order");
    if (order == NULL) {
        order = "asc";
    }
    if (strcmp(order, "asc") == 0) {
        search_descending = 0;
    } else if (strcmp(order, "desc") == 0) {
        search_descending = 1;
    } else {
        res_fail(result, "ARG");
        return ST_BAD_ARG;
    }
    int64_t limit = 100;
    const char *limit_text = parsed_get(parsed, "limit");
    if (!lex_parse_uint(limit_text == NULL ? "100" : limit_text, 100, &limit)) {
        res_fail(result, "ARG");
        return ST_BAD_ARG;
    }

    size_t count = 0;
    Job *jobs = reg_values(registry, &count);
    size_t matched = 0;
    for (size_t index = 0; index < count; index++) {
        if (has_lang && strcmp(jobs[index].lang, lang) != 0) {
            continue;
        }
        if (status != NULL && strcmp(jobs[index].status, status) != 0) {
            continue;
        }
        if (jobs[index].quality < low || jobs[index].quality > high) {
            continue;
        }
        jobs[matched++] = jobs[index];
    }
    qsort(jobs, matched, sizeof(Job), search_compare);
    size_t shown = matched < (size_t)limit ? matched : (size_t)limit;
    char line[RESULT_LINE_SIZE];
    for (size_t index = 0; index < shown; index++) {
        met_format_job(&jobs[index], line, sizeof(line));
        res_add(result, line);
    }
    snprintf(line, sizeof(line), "COUNT matched=%zu shown=%zu", matched, shown);
    res_add(result, line);
    free(jobs);
    return ST_OK;
}
