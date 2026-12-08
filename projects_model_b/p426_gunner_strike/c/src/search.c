#include "common.h"

static int compare_rows(const Enemy *left, const Enemy *right, int sort_key, int descending) {
    i64 left_value = 0;
    i64 right_value = 0;
    if (sort_key == 0) {
        if (left->eid == right->eid) {
            return 0;
        }
        if (descending) {
            return left->eid > right->eid ? -1 : 1;
        }
        return left->eid > right->eid ? 1 : -1;
    }
    left_value = sort_key == 1 ? left->hp : left->bounty;
    right_value = sort_key == 1 ? right->hp : right->bounty;
    if (left_value != right_value) {
        if (descending) {
            return left_value > right_value ? -1 : 1;
        }
        return left_value > right_value ? 1 : -1;
    }
    if (left->eid == right->eid) {
        return 0;
    }
    return left->eid < right->eid ? -1 : 1;
}

Result srch_query(const RunState *state, Registry *registry, const Request *request) {
    const char *optional[] = {"filter", "sort", "limit", "order"};
    Result result;
    Enemy *rows[MAX_ENEMIES];
    int row_count = 0;
    int matched = 0;
    int shown = 0;
    int index = 0;
    int sort_key = 0;
    int descending = 0;
    int mode = 0;
    i64 limit = 0;
    char mode_text[20];
    char sort_text[20];
    char order_text[20];
    res_init(&result);
    if (!state->initialized) {
        res_fail(&result, ST_NOT_INIT);
        return result;
    }
    if (!req_validate(request, NULL, 0, optional, 4)) {
        res_fail(&result, ST_SYNTAX);
        return result;
    }
    snprintf(mode_text, sizeof(mode_text), "%s", req_get(request, "filter") == NULL ? "all" : req_get(request, "filter"));
    snprintf(sort_text, sizeof(sort_text), "%s", req_get(request, "sort") == NULL ? "id" : req_get(request, "sort"));
    snprintf(order_text, sizeof(order_text), "%s", req_get(request, "order") == NULL ? "asc" : req_get(request, "order"));
    lex_lower(mode_text);
    lex_lower(sort_text);
    lex_lower(order_text);
    if (!lex_decode_int(req_get(request, "limit") == NULL ? "0" : req_get(request, "limit"), 0, 20, &limit)) {
        res_fail(&result, ST_RANGE);
        return result;
    }
    if (strcmp(mode_text, "all") == 0) mode = 0;
    else if (strcmp(mode_text, "alive") == 0) mode = 1;
    else if (strcmp(mode_text, "dead") == 0) mode = 2;
    else if (strcmp(mode_text, "elite") == 0) mode = 3;
    else if (strcmp(mode_text, "boss") == 0) mode = 4;
    else if (strcmp(mode_text, "grunt") == 0) mode = 5;
    else {
        res_fail(&result, ST_RANGE);
        return result;
    }
    if (strcmp(sort_text, "id") == 0) sort_key = 0;
    else if (strcmp(sort_text, "hp") == 0) sort_key = 1;
    else if (strcmp(sort_text, "bounty") == 0) sort_key = 2;
    else {
        res_fail(&result, ST_RANGE);
        return result;
    }
    if (strcmp(order_text, "asc") == 0) descending = 0;
    else if (strcmp(order_text, "desc") == 0) descending = 1;
    else {
        res_fail(&result, ST_RANGE);
        return result;
    }
    if (mode == 0) {
        for (index = 0; index < registry->count; index++) {
            rows[row_count++] = &registry->items[index];
        }
    } else if (mode == 1) {
        row_count = reg_alive(registry, rows, MAX_ENEMIES);
    } else if (mode == 2) {
        row_count = reg_dead(registry, rows, MAX_ENEMIES);
    } else {
        Enemy *living[MAX_ENEMIES];
        int alive_count = reg_alive(registry, living, MAX_ENEMIES);
        for (index = 0; index < alive_count; index++) {
            if (strcmp(living[index]->kind, mode_text) == 0) {
                rows[row_count++] = living[index];
            }
        }
    }
    for (index = 1; index < row_count; index++) {
        Enemy *key = rows[index];
        int slot = index;
        while (slot > 0 && compare_rows(rows[slot - 1], key, sort_key, descending) > 0) {
            rows[slot] = rows[slot - 1];
            slot--;
        }
        rows[slot] = key;
    }
    matched = row_count;
    shown = limit > 0 && limit < matched ? (int)limit : matched;
    res_addf(&result, "OK QUERY matched=%d shown=%d", matched, shown);
    for (index = 0; index < shown; index++) {
        char line[MAX_LINE];
        met_enemy_line(rows[index], line, sizeof(line));
        res_add(&result, line);
    }
    res_add(&result, "END QUERY");
    return result;
}
