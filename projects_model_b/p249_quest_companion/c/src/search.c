#include "common.h"

static char srch_sort_key[16];
static char srch_order[8];
static char srch_metric_key[16];

static bool in_values(const char *value, const char *const *values, size_t count) {
    size_t index;
    for (index = 0; index < count; ++index) {
        if (strcmp(value, values[index]) == 0) {
            return true;
        }
    }
    return false;
}

static void srch_upper(char *out, size_t capacity, const char *raw) {
    size_t index;
    size_t length = strlen(raw);
    if (length >= capacity) {
        length = capacity - 1;
    }
    for (index = 0; index < length; ++index) {
        out[index] = (char)toupper((unsigned char)raw[index]);
    }
    out[length] = '\0';
}

static void srch_lower(char *out, size_t capacity, const char *raw) {
    size_t index;
    size_t length = strlen(raw);
    if (length >= capacity) {
        length = capacity - 1;
    }
    for (index = 0; index < length; ++index) {
        out[index] = (char)tolower((unsigned char)raw[index]);
    }
    out[length] = '\0';
}

StatusCode srch_parse_filters(const LexedLine *line, QueryFilters *out, ErrCode *err) {
    static const char *allowed[] = {
        "category", "status", "tag", "min_progress", "max_progress",
        "min_difficulty", "max_difficulty", "sort", "order", "limit"
    };
    static const char *categories[] = {"COMBAT", "EXPLORATION", "PUZZLE", "SOCIAL", "COLLECTION"};
    static const char *statuses[] = {"ACTIVE", "PAUSED", "COMPLETE"};
    static const char *sorts[] = {"id", "progress", "score", "difficulty"};
    const Field *field;
    size_t index;
    memset(out, 0, sizeof(*out));
    out->low_progress = 0;
    out->high_progress = 10000;
    out->low_difficulty = 1;
    out->high_difficulty = 5;
    snprintf(out->sort_key, sizeof(out->sort_key), "id");
    snprintf(out->order, sizeof(out->order), "asc");
    out->limit = 100;
    for (index = 0; index < line->field_count; ++index) {
        if (!in_values(line->fields[index].key, allowed, 10)) {
            return fail_with(err, "ARG");
        }
    }
    field = lex_find_field(line, "category");
    if (field != NULL) {
        srch_upper(out->category, sizeof(out->category), field->value);
        if (!in_values(out->category, categories, 5)) {
            return fail_with(err, "ENUM");
        }
        out->has_category = true;
    }
    field = lex_find_field(line, "status");
    if (field != NULL) {
        srch_upper(out->status, sizeof(out->status), field->value);
        if (!in_values(out->status, statuses, 3)) {
            return fail_with(err, "ENUM");
        }
        out->has_status = true;
    }
    field = lex_find_field(line, "tag");
    if (field != NULL) {
        srch_lower(out->tag, sizeof(out->tag), field->value);
        if (!lex_valid_token(out->tag, QC_MAX_TAG, false)) {
            return fail_with(err, "TAG");
        }
        out->has_tag = true;
    }
    field = lex_find_field(line, "min_progress");
    if (field != NULL && lex_decode_nonneg(field->value, &out->low_progress, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    field = lex_find_field(line, "max_progress");
    if (field != NULL && lex_decode_nonneg(field->value, &out->high_progress, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    field = lex_find_field(line, "min_difficulty");
    if (field != NULL && lex_decode_nonneg(field->value, &out->low_difficulty, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    field = lex_find_field(line, "max_difficulty");
    if (field != NULL && lex_decode_nonneg(field->value, &out->high_difficulty, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (out->low_progress > out->high_progress || out->high_progress > 10000) {
        return fail_with(err, "RANGE");
    }
    if (out->low_difficulty > out->high_difficulty || out->low_difficulty < 1 ||
        out->high_difficulty > 5) {
        return fail_with(err, "RANGE");
    }
    field = lex_find_field(line, "sort");
    if (field != NULL) {
        srch_lower(out->sort_key, sizeof(out->sort_key), field->value);
        if (!in_values(out->sort_key, sorts, 4)) {
            return fail_with(err, "ENUM");
        }
    }
    field = lex_find_field(line, "order");
    if (field != NULL) {
        srch_lower(out->order, sizeof(out->order), field->value);
        if (strcmp(out->order, "asc") != 0 && strcmp(out->order, "desc") != 0) {
            return fail_with(err, "ENUM");
        }
    }
    field = lex_find_field(line, "limit");
    if (field != NULL) {
        if (lex_decode_nonneg(field->value, &out->limit, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (out->limit < 1 || out->limit > 100) {
            return fail_with(err, "RANGE");
        }
    }
    return ST_OK;
}

static bool srch_matches(const Quest *quest, const QueryFilters *criteria) {
    size_t index;
    int64_t progress;
    if (criteria->has_category && strcmp(quest->category, criteria->category) != 0) {
        return false;
    }
    if (criteria->has_status && strcmp(quest->status, criteria->status) != 0) {
        return false;
    }
    if (criteria->has_tag) {
        bool found = false;
        for (index = 0; index < quest->tag_count; ++index) {
            if (strcmp(quest->tags[index], criteria->tag) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    progress = dom_progress(quest);
    if (progress < criteria->low_progress || progress > criteria->high_progress) {
        return false;
    }
    if (quest->difficulty < criteria->low_difficulty ||
        quest->difficulty > criteria->high_difficulty) {
        return false;
    }
    return true;
}

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    const Quest *left = (const Quest *)left_ptr;
    const Quest *right = (const Quest *)right_ptr;
    if (strcmp(srch_sort_key, "id") == 0) {
        int ids = strcmp(left->id, right->id);
        return strcmp(srch_order, "desc") == 0 ? -ids : ids;
    }
    {
        int64_t left_value = strcmp(srch_sort_key, "progress") == 0 ? dom_progress(left) :
                             strcmp(srch_sort_key, "score") == 0 ? dom_score(left) :
                             left->difficulty;
        int64_t right_value = strcmp(srch_sort_key, "progress") == 0 ? dom_progress(right) :
                              strcmp(srch_sort_key, "score") == 0 ? dom_score(right) :
                              right->difficulty;
        if (left_value != right_value) {
            if (strcmp(srch_order, "desc") == 0) {
                return left_value > right_value ? -1 : 1;
            }
            return left_value < right_value ? -1 : 1;
        }
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_filter(const Registry *reg, const LexedLine *line, Quest *out,
                       size_t capacity, size_t *out_count, ErrCode *err) {
    QueryFilters criteria;
    Quest *selected;
    size_t count = 0;
    size_t index;
    StatusCode status = srch_parse_filters(line, &criteria, err);
    if (status != ST_OK) {
        return status;
    }
    selected = (Quest *)malloc((reg->count == 0 ? 1 : reg->count) * sizeof(Quest));
    if (selected == NULL) {
        return fail_with(err, "CMD");
    }
    for (index = 0; index < reg->count; ++index) {
        if (srch_matches(&reg->items[index], &criteria)) {
            selected[count] = reg->items[index];
            count += 1;
        }
    }
    snprintf(srch_sort_key, sizeof(srch_sort_key), "%s", criteria.sort_key);
    snprintf(srch_order, sizeof(srch_order), "%s", criteria.order);
    qsort(selected, count, sizeof(Quest), srch_compare);
    if (count > (size_t)criteria.limit) {
        count = (size_t)criteria.limit;
    }
    if (count > capacity) {
        count = capacity;
    }
    for (index = 0; index < count; ++index) {
        out[index] = selected[index];
    }
    *out_count = count;
    free(selected);
    return ST_OK;
}

static int srch_rank_compare(const void *left_ptr, const void *right_ptr) {
    const Quest *left = (const Quest *)left_ptr;
    const Quest *right = (const Quest *)right_ptr;
    int64_t left_value = srch_metric_value(left, srch_metric_key);
    int64_t right_value = srch_metric_value(right, srch_metric_key);
    if (left_value != right_value) {
        return left_value > right_value ? -1 : 1;
    }
    if (dom_progress(left) != dom_progress(right)) {
        return dom_progress(left) > dom_progress(right) ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_leaderboard(const Registry *reg, const LexedLine *line, Quest *out,
                            size_t capacity, size_t *out_count, char *metric,
                            size_t metric_cap, ErrCode *err) {
    const Field *field;
    Quest *ranked;
    size_t count;
    size_t index;
    int64_t top;
    size_t field_index;
    for (field_index = 0; field_index < line->field_count; ++field_index) {
        if (strcmp(line->fields[field_index].key, "metric") != 0 &&
            strcmp(line->fields[field_index].key, "top") != 0) {
            return fail_with(err, "ARG");
        }
    }
    field = lex_find_field(line, "metric");
    if (field == NULL) {
        return fail_with(err, "ARG");
    }
    srch_lower(srch_metric_key, sizeof(srch_metric_key), field->value);
    if (strcmp(srch_metric_key, "progress") != 0 && strcmp(srch_metric_key, "score") != 0 &&
        strcmp(srch_metric_key, "difficulty") != 0) {
        return fail_with(err, "ENUM");
    }
    top = 5;
    field = lex_find_field(line, "top");
    if (field != NULL) {
        if (lex_decode_nonneg(field->value, &top, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (top < 1 || top > 20) {
            return fail_with(err, "RANGE");
        }
    }
    ranked = (Quest *)malloc((reg->count == 0 ? 1 : reg->count) * sizeof(Quest));
    if (ranked == NULL) {
        return fail_with(err, "CMD");
    }
    for (index = 0; index < reg->count; ++index) {
        ranked[index] = reg->items[index];
    }
    qsort(ranked, reg->count, sizeof(Quest), srch_rank_compare);
    count = reg->count;
    if (count > (size_t)top) {
        count = (size_t)top;
    }
    if (count > capacity) {
        count = capacity;
    }
    for (index = 0; index < count; ++index) {
        out[index] = ranked[index];
    }
    *out_count = count;
    snprintf(metric, metric_cap, "%s", srch_metric_key);
    free(ranked);
    return ST_OK;
}

int64_t srch_metric_value(const Quest *quest, const char *metric) {
    if (strcmp(metric, "progress") == 0) {
        return dom_progress(quest);
    }
    if (strcmp(metric, "score") == 0) {
        return dom_score(quest);
    }
    return quest->difficulty;
}
