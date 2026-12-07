#include "common.h"

static bool srch_key_allowed(const char *key)
{
    static const char *keys[] = {
        "id", "dept", "owner", "status", "date_from", "date_to",
        "min_duration", "max_duration", "min_actions"
    };
    size_t index;
    for (index = 0; index < sizeof(keys) / sizeof(keys[0]); ++index) {
        if (strcmp(key, keys[index]) == 0) {
            return true;
        }
    }
    return false;
}

static StatusCode srch_copy_name(char *target, const char *value)
{
    const char *validated = NULL;
    StatusCode status = lex_valid_name(value, 32, &validated);
    if (status != ST_OK) {
        return status;
    }
    strcpy(target, validated);
    return ST_OK;
}

StatusCode srch_filters(const Args *args, Criteria *out)
{
    int index;
    memset(out, 0, sizeof(*out));
    for (index = 0; index < args->count; ++index) {
        if (!srch_key_allowed(args->items[index].key)) {
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < args->count; ++index) {
        const char *key = args->items[index].key;
        const char *text = args->items[index].value;
        StatusCode status = ST_OK;
        if (strcmp(key, "id") == 0) {
            status = srch_copy_name(out->id, text);
            out->has_id = status == ST_OK;
        } else if (strcmp(key, "dept") == 0) {
            status = srch_copy_name(out->dept, text);
            out->has_dept = status == ST_OK;
        } else if (strcmp(key, "owner") == 0) {
            status = srch_copy_name(out->owner, text);
            out->has_owner = status == ST_OK;
        } else if (strcmp(key, "status") == 0) {
            status = dom_status_parse(text, &out->status);
            out->has_status = status == ST_OK;
        } else if (strcmp(key, "date_from") == 0) {
            status = lex_parse_date(text, &out->date_from);
            out->has_date_from = status == ST_OK;
        } else if (strcmp(key, "date_to") == 0) {
            status = lex_parse_date(text, &out->date_to);
            out->has_date_to = status == ST_OK;
        } else {
            int64_t value = 0;
            status = lex_parse_int(text, 0, 1600, &value);
            if (status == ST_OK && strcmp(key, "min_duration") == 0) {
                out->min_duration = value;
                out->has_min_duration = true;
            } else if (status == ST_OK && strcmp(key, "max_duration") == 0) {
                out->max_duration = value;
                out->has_max_duration = true;
            } else if (status == ST_OK) {
                out->min_actions = value;
                out->has_min_actions = true;
            }
        }
        if (status != ST_OK) {
            return status;
        }
    }
    if (out->has_date_from && out->has_date_to && out->date_from > out->date_to) {
        return ST_RANGE;
    }
    if (out->has_min_duration && out->has_max_duration &&
        out->min_duration > out->max_duration) {
        return ST_RANGE;
    }
    return ST_OK;
}

bool srch_matches(const Record *record, const Criteria *criteria)
{
    if (criteria->has_id && strcmp(record->id, criteria->id) != 0) {
        return false;
    }
    if (criteria->has_dept && strcmp(record->dept, criteria->dept) != 0) {
        return false;
    }
    if (criteria->has_owner && strcmp(record->owner, criteria->owner) != 0) {
        return false;
    }
    if (criteria->has_status && record->status != criteria->status) {
        return false;
    }
    if (criteria->has_date_from && record->date < criteria->date_from) {
        return false;
    }
    if (criteria->has_date_to && record->date > criteria->date_to) {
        return false;
    }
    if (criteria->has_min_duration && record->duration < criteria->min_duration) {
        return false;
    }
    if (criteria->has_max_duration && record->duration > criteria->max_duration) {
        return false;
    }
    if (criteria->has_min_actions && record->actions < criteria->min_actions) {
        return false;
    }
    return true;
}

static int srch_compare_records(const void *left, const void *right)
{
    const Record *a = left;
    const Record *b = right;
    if (a->date != b->date) {
        return a->date < b->date ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_filter(const Registry *registry, const Args *args,
                       Record out[MAX_RECORDS], int *count)
{
    Criteria criteria;
    int found = 0;
    StatusCode status = srch_filters(args, &criteria);
    if (status != ST_OK) {
        return status;
    }
    for (int index = 0; index < registry->count; ++index) {
        if (srch_matches(&registry->rows[index], &criteria)) {
            out[found] = registry->rows[index];
            found += 1;
        }
    }
    qsort(out, (size_t)found, sizeof(Record), srch_compare_records);
    *count = found;
    return ST_OK;
}

int64_t srch_metric(const Record *record, const char *metric)
{
    if (strcmp(metric, "score") == 0) {
        return dom_score(record);
    }
    if (strcmp(metric, "density") == 0) {
        return dom_density(record);
    }
    if (strcmp(metric, "attendance") == 0) {
        return record->attendees;
    }
    return record->duration;
}

static int srch_compare_ranked(const void *left, const void *right)
{
    const Ranked *a = left;
    const Ranked *b = right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->record.id, b->record.id);
}

StatusCode srch_leaderboard(const Registry *registry, const Args *args, RankBoard *board)
{
    const char *metric;
    const char *dept = NULL;
    int64_t k;
    int total = 0;
    StatusCode status;
    for (int index = 0; index < args->count; ++index) {
        const char *key = args->items[index].key;
        if (strcmp(key, "metric") != 0 && strcmp(key, "k") != 0 && strcmp(key, "dept") != 0) {
            return ST_BAD_ARG;
        }
    }
    if (!args_has(args, "metric") || !args_has(args, "k")) {
        return ST_BAD_ARG;
    }
    metric = args_get(args, "metric");
    if (strcmp(metric, "score") != 0 && strcmp(metric, "density") != 0 &&
        strcmp(metric, "attendance") != 0 && strcmp(metric, "duration") != 0) {
        return ST_BAD_ARG;
    }
    status = lex_parse_int(args_get(args, "k"), 1, 20, &k);
    if (status != ST_OK) {
        return status;
    }
    if (args_has(args, "dept")) {
        dept = args_get(args, "dept");
        {
            const char *validated = NULL;
            status = lex_valid_name(dept, 24, &validated);
            if (status != ST_OK) {
                return status;
            }
            dept = validated;
        }
    }
    for (int index = 0; index < registry->count; ++index) {
        const Record *record = &registry->rows[index];
        if (dept != NULL && strcmp(record->dept, dept) != 0) {
            continue;
        }
        board->rows[total].record = *record;
        board->rows[total].value = srch_metric(record, metric);
        total += 1;
    }
    qsort(board->rows, (size_t)total, sizeof(Ranked), srch_compare_ranked);
    board->count = (int)k < total ? (int)k : total;
    strcpy(board->metric, metric);
    return ST_OK;
}
