#include "common.h"

static const char *RANGE_KEYS[8] = {"min_gold", "max_gold", "min_food", "max_food",
                                    "min_troops", "max_troops", "min_power", "max_power"};
static const char *SORT_KEYS[7] = {"id", "name", "gold", "food", "troops", "power", "stability"};
static const char *METRICS[5] = {"gold", "food", "troops", "power", "stability"};
static int sort_mode = 0;
static int sort_desc = 0;

const char *srch_format_row(const Kingdom *kingdom, char *buffer, size_t size) {
    snprintf(buffer, size, "ROW id=%s name=%s gold=%" PRId64 " food=%" PRId64
             " troops=%" PRId64 " pop=%" PRId64 " stability=%" PRId64
             " power=%" PRId64, kingdom->kid, kingdom->name, kingdom->gold,
             kingdom->food, kingdom->troops, kingdom->pop, kingdom->stability,
             dom_power(kingdom));
    return buffer;
}

static int compare_rows(const void *left_ptr, const void *right_ptr) {
    const Kingdom *left = *(const Kingdom *const *)left_ptr;
    const Kingdom *right = *(const Kingdom *const *)right_ptr;
    int cmp = 0;
    if (sort_mode == 0) cmp = strcmp(left->kid, right->kid);
    else if (sort_mode == 1) cmp = strcmp(left->name, right->name);
    else if (sort_mode == 2) cmp = left->gold < right->gold ? -1 : left->gold > right->gold;
    else if (sort_mode == 3) cmp = left->food < right->food ? -1 : left->food > right->food;
    else if (sort_mode == 4) cmp = left->troops < right->troops ? -1 : left->troops > right->troops;
    else if (sort_mode == 5) {
        int64_t a = dom_power(left), b = dom_power(right);
        cmp = a < b ? -1 : a > b;
    } else cmp = left->stability < right->stability ? -1 : left->stability > right->stability;
    if (cmp != 0) return sort_desc ? -cmp : cmp;
    return strcmp(left->kid, right->kid);
}

static StatusCode fail_result(Result *result, StatusCode status) {
    result_fail(result, status);
    return status;
}

StatusCode srch_filter(const Registry *registry, const Command *command, Result *result) {
    const char *const required[] = {"mode"};
    const char *const optional[] = {"min_gold", "max_gold", "min_food", "max_food",
        "min_troops", "max_troops", "min_power", "max_power", "sort", "order", "limit"};
    StatusCode status = lex_check_keys(command, required, 1, optional, 11);
    if (status != ST_OK) return fail_result(result, status);
    const char *sort_key = lex_get(command, "sort");
    const char *order = lex_get(command, "order");
    if (sort_key == NULL) sort_key = "id";
    if (order == NULL) order = "asc";
    sort_mode = -1;
    for (int i = 0; i < 7; ++i) if (strcmp(sort_key, SORT_KEYS[i]) == 0) sort_mode = i;
    if (sort_mode < 0 || (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0)) {
        return fail_result(result, ST_BAD_ARG);
    }
    sort_desc = strcmp(order, "desc") == 0;
    int64_t limit = 10;
    const char *limit_text = lex_get(command, "limit");
    if (limit_text != NULL) {
        status = lex_parse_uint(limit_text, &limit);
        if (status != ST_OK) return fail_result(result, status);
    }
    if (limit < 1 || limit > 50) return fail_result(result, ST_BAD_ARG);
    int64_t bounds[8];
    bool present[8];
    memset(present, 0, sizeof(present));
    for (int i = 0; i < 8; ++i) {
        const char *text = lex_get(command, RANGE_KEYS[i]);
        if (text != NULL) {
            status = lex_parse_uint(text, &bounds[i]);
            if (status != ST_OK) return fail_result(result, status);
            present[i] = true;
        }
    }
    for (int i = 0; i < 8; i += 2) {
        if (present[i] && present[i + 1] && bounds[i] > bounds[i + 1]) {
            return fail_result(result, ST_BAD_ARG);
        }
    }
    const Kingdom *rows[REG_CAP];
    int count = 0;
    for (int i = 0; i < registry->count; ++i) {
        const Kingdom *k = &registry->items[i];
        bool match = true;
        for (int j = 0; j < 8; ++j) {
            if (!present[j]) continue;
            int64_t value = j == 0 || j == 1 ? k->gold : j == 2 || j == 3 ? k->food :
                            j == 4 || j == 5 ? k->troops : dom_power(k);
            if ((j % 2 == 0 && value < bounds[j]) || (j % 2 == 1 && value > bounds[j])) {
                match = false;
            }
        }
        if (match) rows[count++] = k;
    }
    qsort(rows, (size_t)count, sizeof(rows[0]), compare_rows);
    result_ok(result);
    char line[160];
    snprintf(line, sizeof(line), "FILTER count=%d", count);
    result_add(result, line);
    for (int i = 0; i < count && i < (int)limit; ++i) {
        result_add(result, srch_format_row(rows[i], line, sizeof(line)));
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const Command *command, Result *result) {
    const char *const required[] = {"mode", "metric"};
    const char *const optional[] = {"limit"};
    StatusCode status = lex_check_keys(command, required, 2, optional, 1);
    if (status != ST_OK) return fail_result(result, status);
    const char *metric = lex_get(command, "metric");
    sort_mode = -1;
    for (int i = 0; i < 5; ++i) {
        if (strcmp(metric, METRICS[i]) == 0) sort_mode = i == 0 ? 2 : i == 1 ? 3 : i == 2 ? 4 : i == 3 ? 5 : 6;
    }
    if (sort_mode < 0) return fail_result(result, ST_BAD_ARG);
    sort_desc = 1;
    int64_t limit = 5;
    const char *limit_text = lex_get(command, "limit");
    if (limit_text != NULL) {
        status = lex_parse_uint(limit_text, &limit);
        if (status != ST_OK) return fail_result(result, status);
    }
    if (limit < 1 || limit > 50) return fail_result(result, ST_BAD_ARG);
    const Kingdom *rows[REG_CAP];
    for (int i = 0; i < registry->count; ++i) rows[i] = &registry->items[i];
    qsort(rows, (size_t)registry->count, sizeof(rows[0]), compare_rows);
    result_ok(result);
    char line[160];
    snprintf(line, sizeof(line), "LEADERBOARD metric=%s count=%d", metric, registry->count);
    result_add(result, line);
    for (int i = 0; i < registry->count && i < (int)limit; ++i) {
        result_add(result, srch_format_row(rows[i], line, sizeof(line)));
    }
    return ST_OK;
}

StatusCode srch_report(const Registry *registry, const Command *command, Result *result) {
    const char *const required[] = {"mode", "id"};
    StatusCode status = lex_check_keys(command, required, 2, NULL, 0);
    if (status != ST_OK) return fail_result(result, status);
    const char *kid = lex_get(command, "id");
    const Kingdom *k = reg_get_const(registry, kid);
    if (k == NULL) return fail_result(result, ST_NOT_FOUND);
    int allies, wars;
    reg_relation_counts(registry, kid, &allies, &wars);
    result_ok(result);
    char line[256];
    snprintf(line, sizeof(line), "REPORT id=%s name=%s gold=%" PRId64 " food=%" PRId64
             " troops=%" PRId64 " pop=%" PRId64 " stability=%" PRId64 " power=%" PRId64
             " farm=%" PRId64 " barracks=%" PRId64 " market=%" PRId64 " wall=%" PRId64
             " allies=%d wars=%d", k->kid, k->name, k->gold, k->food, k->troops,
             k->pop, k->stability, dom_power(k), k->farm, k->barracks, k->market,
             k->wall, allies, wars);
    result_add(result, line);
    return ST_OK;
}
