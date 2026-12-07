#include "common.h"

static StatusCode read_bound(const ParsedLine *line, const char *key, int64_t high,
                             bool *present, int64_t *slot) {
    const char *value = lex_find(line, key);
    if (value == NULL) return ST_OK;
    *present = true;
    return lex_parse_uint(value, 0, high, slot);
}

static int grade_rank(const char *grade) {
    if (strcmp(grade, "CRITICAL") == 0) return 3;
    if (strcmp(grade, "HIGH") == 0) return 2;
    if (strcmp(grade, "MEDIUM") == 0) return 1;
    return 0;
}

static bool less_value(const Snippet *left, const Snippet *right,
                       const char *key) {
    if (strcmp(key, "id") == 0) return strcmp(left->id, right->id) < 0;
    if (strcmp(key, "lang") == 0) return strcmp(left->lang, right->lang) < 0;
    if (strcmp(key, "grade") == 0) {
        return grade_rank(left->grade) < grade_rank(right->grade);
    }
    if (strcmp(key, "risk") == 0) return left->risk < right->risk;
    if (strcmp(key, "loc") == 0) return left->loc < right->loc;
    if (strcmp(key, "cyclo") == 0) return left->cyclo < right->cyclo;
    if (strcmp(key, "depth") == 0) return left->depth < right->depth;
    return left->dup < right->dup;
}

static bool comes_before(const Snippet *left, const Snippet *right,
                         const char *key, const char *order) {
    bool descending = strcmp(order, "desc") == 0;
    if (strcmp(key, "id") == 0) {
        int comparison = strcmp(left->id, right->id);
        return descending ? comparison > 0 : comparison < 0;
    }
    bool forward = less_value(left, right, key);
    bool backward = less_value(right, left, key);
    if (!forward && !backward) return strcmp(left->id, right->id) < 0;
    return descending ? backward : forward;
}

static void sort_snippets(Snippet *items, int count, const char *key,
                          const char *order) {
    for (int i = 1; i < count; ++i) {
        Snippet pending = items[i];
        int j = i - 1;
        while (j >= 0 && comes_before(&pending, &items[j], key, order)) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = pending;
    }
}

static bool matches_filter(const Snippet *snippet, const FilterSpec *spec) {
    if (spec->has_lang && strcmp(snippet->lang, spec->lang) != 0) return false;
    if (spec->has_grade && strcmp(snippet->grade, spec->grade) != 0) return false;
    if (spec->has_risk_min && snippet->risk < spec->risk_min) return false;
    if (spec->has_risk_max && snippet->risk > spec->risk_max) return false;
    if (spec->has_cyclo_min && snippet->cyclo < spec->cyclo_min) return false;
    if (spec->has_cyclo_max && snippet->cyclo > spec->cyclo_max) return false;
    if (spec->has_depth_min && snippet->depth < spec->depth_min) return false;
    if (spec->has_depth_max && snippet->depth > spec->depth_max) return false;
    if (spec->has_dup_min && snippet->dup < spec->dup_min) return false;
    if (spec->has_dup_max && snippet->dup > spec->dup_max) return false;
    return true;
}

static StatusCode check_range(bool has_low, int64_t low, bool has_high,
                              int64_t high) {
    if (has_low && has_high && low > high) return ST_BAD_ARG;
    return ST_OK;
}

StatusCode srch_build_filter(const ParsedLine *line, FilterSpec *out) {
    const char *allowed[] = {"lang", "grade", "risk_min", "risk_max",
        "cyclo_min", "cyclo_max", "depth_min", "depth_max", "dup_min",
        "dup_max", "sort", "order", "limit"};
    const char *langs[] = {"c", "cpp", "js", "py"};
    const char *sorts[] = {"id", "risk", "grade", "loc", "cyclo", "depth", "dup"};
    const char *orders[] = {"asc", "desc"};
    const char *value;
    StatusCode status;
    memset(out, 0, sizeof(*out));
    status = lex_ensure_keys(line, allowed, 13, NULL, 0);
    if (status != ST_OK) return status;
    value = lex_find(line, "lang");
    if (value != NULL) {
        status = lex_parse_choice(value, langs, 4, out->lang, sizeof(out->lang));
        if (status != ST_OK) return status;
        out->has_lang = true;
    }
    value = lex_find(line, "grade");
    if (value != NULL) {
        size_t length = strlen(value);
        if (length >= sizeof(out->grade)) return ST_BAD_ARG;
        strncpy(out->grade, value, sizeof(out->grade) - 1);
        out->grade[sizeof(out->grade) - 1] = '\0';
        for (size_t i = 0; out->grade[i] != '\0'; ++i) {
            out->grade[i] = (char)toupper((unsigned char)out->grade[i]);
        }
        if (strcmp(out->grade, "LOW") != 0 && strcmp(out->grade, "MEDIUM") != 0 &&
            strcmp(out->grade, "HIGH") != 0 && strcmp(out->grade, "CRITICAL") != 0) {
            return ST_BAD_ARG;
        }
        out->has_grade = true;
    }
    status = read_bound(line, "risk_min", 10000, &out->has_risk_min, &out->risk_min);
    if (status == ST_OK) status = read_bound(line, "risk_max", 10000, &out->has_risk_max, &out->risk_max);
    if (status == ST_OK) status = read_bound(line, "cyclo_min", 10000, &out->has_cyclo_min, &out->cyclo_min);
    if (status == ST_OK) status = read_bound(line, "cyclo_max", 10000, &out->has_cyclo_max, &out->cyclo_max);
    if (status == ST_OK) status = read_bound(line, "depth_min", 1000, &out->has_depth_min, &out->depth_min);
    if (status == ST_OK) status = read_bound(line, "depth_max", 1000, &out->has_depth_max, &out->depth_max);
    if (status == ST_OK) status = read_bound(line, "dup_min", 1000, &out->has_dup_min, &out->dup_min);
    if (status == ST_OK) status = read_bound(line, "dup_max", 1000, &out->has_dup_max, &out->dup_max);
    if (status != ST_OK) return status;
    status = check_range(out->has_risk_min, out->risk_min, out->has_risk_max, out->risk_max);
    if (status != ST_OK) return status;
    status = check_range(out->has_cyclo_min, out->cyclo_min, out->has_cyclo_max, out->cyclo_max);
    if (status != ST_OK) return status;
    status = check_range(out->has_depth_min, out->depth_min, out->has_depth_max, out->depth_max);
    if (status != ST_OK) return status;
    status = check_range(out->has_dup_min, out->dup_min, out->has_dup_max, out->dup_max);
    if (status != ST_OK) return status;
    value = lex_find(line, "sort");
    status = lex_parse_choice(value == NULL ? "id" : value, sorts, 7,
                              out->sort_key, sizeof(out->sort_key));
    if (status != ST_OK) return status;
    value = lex_find(line, "order");
    status = lex_parse_choice(value == NULL ? "asc" : value, orders, 2,
                              out->order, sizeof(out->order));
    if (status != ST_OK) return status;
    value = lex_find(line, "limit");
    return lex_parse_uint(value == NULL ? "0" : value, 0, 1000, &out->limit);
}

StatusCode srch_build_leader(const ParsedLine *line, LeaderSpec *out) {
    const char *allowed[] = {"metric", "top", "order"};
    const char *metrics[] = {"risk", "loc", "cyclo", "depth", "dup"};
    const char *orders[] = {"asc", "desc"};
    const char *value;
    StatusCode status;
    memset(out, 0, sizeof(*out));
    status = lex_ensure_keys(line, allowed, 3, NULL, 0);
    if (status != ST_OK) return status;
    value = lex_find(line, "metric");
    status = lex_parse_choice(value == NULL ? "risk" : value, metrics, 5,
                              out->metric, sizeof(out->metric));
    if (status != ST_OK) return status;
    value = lex_find(line, "top");
    status = lex_parse_uint(value == NULL ? "3" : value, 1, 100, &out->top);
    if (status != ST_OK) return status;
    value = lex_find(line, "order");
    return lex_parse_choice(value == NULL ? "desc" : value, orders, 2,
                            out->order, sizeof(out->order));
}

int srch_filter(const Snippet *items, int count, const FilterSpec *spec,
                Snippet *out, int cap) {
    int chosen = 0;
    for (int i = 0; i < count && chosen < cap; ++i) {
        if (matches_filter(&items[i], spec)) out[chosen++] = items[i];
    }
    sort_snippets(out, chosen, spec->sort_key, spec->order);
    if (spec->limit > 0 && (int64_t)chosen > spec->limit) {
        chosen = (int)spec->limit;
    }
    return chosen;
}

int srch_rank(const Snippet *items, int count, const LeaderSpec *spec,
              Snippet *out, int cap) {
    int chosen = count < cap ? count : cap;
    for (int i = 0; i < chosen; ++i) out[i] = items[i];
    sort_snippets(out, chosen, spec->metric, spec->order);
    if ((int64_t)chosen > spec->top) chosen = (int)spec->top;
    return chosen;
}
