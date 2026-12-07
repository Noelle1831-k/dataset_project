#include "common.h"

static void srch_case(char *dst, size_t cap, const char *src, bool upper)
{
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    for (size_t i = 0; i < len; i++) {
        dst[i] = (char)(upper ? toupper((unsigned char)src[i]) : tolower((unsigned char)src[i]));
    }
    dst[len] = '\0';
}

const char *srch_read_spec(const Fields *fields, FilterSpec *spec)
{
    memset(spec, 0, sizeof(*spec));
    spec->sort_index = dom_sort_index("id");
    for (int i = 0; i < fields->count; i++) {
        const char *key = fields->items[i].key;
        const char *value = fields->items[i].value;
        if (strcmp(key, "lang") == 0) {
            srch_case(spec->lang, sizeof(spec->lang), value, true);
            if (dom_lang_index(spec->lang) < 0) {
                return "BAD_ARG";
            }
            spec->has_lang = true;
        } else if (strcmp(key, "class") == 0) {
            srch_case(spec->cls, sizeof(spec->cls), value, true);
            if (dom_class_index(spec->cls) < 0) {
                return "BAD_ARG";
            }
            spec->has_class = true;
        } else if (strcmp(key, "min_eff") == 0) {
            const char *bad = lex_decode_int(value, 0, 10000, &spec->min_eff);
            if (bad != NULL) {
                return bad;
            }
            spec->has_min = true;
        } else if (strcmp(key, "max_eff") == 0) {
            const char *bad = lex_decode_int(value, 0, 10000, &spec->max_eff);
            if (bad != NULL) {
                return bad;
            }
            spec->has_max = true;
        } else if (strcmp(key, "sort") == 0) {
            char lower[VALUE_CAP];
            srch_case(lower, sizeof(lower), value, false);
            int index = dom_sort_index(lower);
            if (index < 0) {
                return "BAD_ARG";
            }
            spec->sort_index = index;
        } else if (strcmp(key, "order") == 0) {
            char lower[VALUE_CAP];
            srch_case(lower, sizeof(lower), value, false);
            if (strcmp(lower, "asc") == 0) {
                spec->desc = false;
            } else if (strcmp(lower, "desc") == 0) {
                spec->desc = true;
            } else {
                return "BAD_ARG";
            }
        } else {
            return "BAD_ARG";
        }
    }
    if (spec->has_min && spec->has_max && spec->min_eff > spec->max_eff) {
        return "BAD_ARG";
    }
    return NULL;
}

bool srch_accepts(const Record *record, const FilterSpec *spec)
{
    int64_t score = dom_efficiency(record);
    if (spec->has_lang && strcmp(record->lang, spec->lang) != 0) {
        return false;
    }
    if (spec->has_class && strcmp(dom_classify(record->time), spec->cls) != 0) {
        return false;
    }
    if (spec->has_min && score < spec->min_eff) {
        return false;
    }
    if (spec->has_max && score > spec->max_eff) {
        return false;
    }
    return true;
}

int64_t srch_metric_value(const Record *record, int metric_index)
{
    return srch_sort_value(record, metric_index + 1);
}

int64_t srch_sort_value(const Record *record, int key)
{
    if (key == 0) {
        return record->rid;
    }
    if (key == 1) {
        return dom_efficiency(record);
    }
    if (key == 2) {
        return record->time;
    }
    return record->space;
}

static bool srch_before(const Record *left, const Record *right, const FilterSpec *spec)
{
    int64_t a = srch_sort_value(left, spec->sort_index);
    int64_t b = srch_sort_value(right, spec->sort_index);
    if (a != b) {
        return spec->desc ? a > b : a < b;
    }
    return left->rid < right->rid;
}

void srch_select(const RecordList *records, const FilterSpec *spec, RecordList *out)
{
    rl_init(out);
    for (size_t i = 0; i < records->size; i++) {
        if (srch_accepts(&records->items[i], spec)) {
            if (!rl_push(out, &records->items[i])) {
                return;
            }
        }
    }
    for (size_t i = 1; i < out->size; i++) {
        Record key = out->items[i];
        size_t j = i;
        while (j > 0 && srch_before(&key, &out->items[j - 1], spec)) {
            out->items[j] = out->items[j - 1];
            j--;
        }
        out->items[j] = key;
    }
}

static bool srch_board_before(const Record *left, const Record *right, int metric)
{
    int64_t a = srch_metric_value(left, metric);
    int64_t b = srch_metric_value(right, metric);
    if (a != b) {
        return a > b;
    }
    int64_t sa = dom_efficiency(left);
    int64_t sb = dom_efficiency(right);
    if (sa != sb) {
        return sa > sb;
    }
    if (left->time != right->time) {
        return left->time < right->time;
    }
    if (left->space != right->space) {
        return left->space < right->space;
    }
    return left->rid < right->rid;
}

void srch_leaderboard(const RecordList *records, int metric_index, int top,
                      RecordList *out)
{
    rl_init(out);
    for (size_t i = 0; i < records->size; i++) {
        if (!rl_push(out, &records->items[i])) {
            return;
        }
    }
    for (size_t i = 1; i < out->size; i++) {
        Record key = out->items[i];
        size_t j = i;
        while (j > 0 && srch_board_before(&key, &out->items[j - 1], metric_index)) {
            out->items[j] = out->items[j - 1];
            j--;
        }
        out->items[j] = key;
    }
    if (top >= 0 && out->size > (size_t)top) {
        out->size = (size_t)top;
    }
}

const char *srch_read_board_args(const Fields *fields, BoardArgs *args)
{
    const char *raw = NULL;
    args->metric_index = 0;
    if (!lex_has(fields, "top")) {
        return "BAD_ARG";
    }
    if (lex_require(fields, "top", &raw) != NULL) {
        return "BAD_ARG";
    }
    int64_t top = 0;
    const char *bad = lex_decode_int(raw, 1, 1000, &top);
    if (bad != NULL) {
        return bad;
    }
    args->top = (int)top;
    if (lex_has(fields, "metric")) {
        if (lex_require(fields, "metric", &raw) != NULL) {
            return "BAD_ARG";
        }
        char lower[VALUE_CAP];
        srch_case(lower, sizeof(lower), raw, false);
        int index = dom_metric_index(lower);
        if (index < 0) {
            return "BAD_ARG";
        }
        args->metric_index = index;
    }
    for (int i = 0; i < fields->count; i++) {
        if (strcmp(fields->items[i].key, "top") != 0 &&
            strcmp(fields->items[i].key, "metric") != 0) {
            return "BAD_ARG";
        }
    }
    return NULL;
}
