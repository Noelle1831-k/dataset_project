#include "common.h"

static const char *const SORT_NAMES[] = {"id", "area", "kind", "pos"};
static const char *const STATUS_NAMES[] = {"placed", "removed", "all"};

static bool text_or(const Args *args, const char *key, const char *fallback, char *out, size_t cap, Error *err) {
    if (!lex_args_has(args, key)) {
        if (strlen(fallback) >= cap) { err_set(err, "TYPE"); return false; }
        strcpy(out, fallback);
        return true;
    }
    return lex_text(args, key, out, cap, err);
}

static bool parse_report(const Args *args, ReportQuery *query, Error *err) {
    if (!text_or(args, "kind", "all", query->kind, sizeof(query->kind), err)) return false;
    if (strcmp(query->kind, "all") != 0 && !dom_kind_valid(query->kind)) { err_set(err, "TYPE"); return false; }
    if (!lex_enum(args, "status", STATUS_NAMES, 3, query->status, sizeof(query->status), err)) {
        if (!lex_args_has(args, "status")) { strcpy(query->status, "all"); }
        else return false;
    }
    if (!lex_enum(args, "sort", SORT_NAMES, 4, query->sort, sizeof(query->sort), err)) {
        if (!lex_args_has(args, "sort")) { strcpy(query->sort, "id"); }
        else return false;
    }
    if (!lex_opt_int(args, "limit", 0, &query->limit, err)) return false;
    if (!lex_opt_int(args, "hint", 0, &query->hint, err)) return false;
    if (query->limit < 0 || query->limit > 1000 || query->hint < 0 || query->hint > 1) {
        err_set(err, "BOUNDS");
        return false;
    }
    return true;
}

static bool order_less(const Block *left, const Block *right, const char *mode) {
    if (strcmp(mode, "area") == 0 && left->area != right->area) return left->area > right->area;
    if (strcmp(mode, "kind") == 0 && strcmp(left->kind, right->kind) != 0) return strcmp(left->kind, right->kind) < 0;
    if (strcmp(mode, "pos") == 0 && left->row != right->row) return left->row < right->row;
    if (strcmp(mode, "pos") == 0 && left->col != right->col) return left->col < right->col;
    return left->id < right->id;
}

static void insertion_sort(Block *rows, int count, const char *mode) {
    int i;
    for (i = 1; i < count; i++) {
        Block key = rows[i];
        int j = i - 1;
        while (j >= 0 && order_less(&key, &rows[j], mode)) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = key;
    }
}

bool srch_execute(const Game *game, const Args *args, QueryResult *result, Error *err) {
    ReportQuery query;
    int i;
    result->rows = NULL;
    result->count = 0;
    if (!parse_report(args, &query, err)) return false;
    if (game->registry.count > 0) {
        result->rows = (Block *)malloc((size_t)game->registry.count * sizeof(Block));
        if (result->rows == NULL) { err_set(err, "ARG"); return false; }
    }
    for (i = 0; i < game->registry.count; i++) {
        const Block *block = &game->registry.items[i];
        if (strcmp(query.kind, "all") != 0 && strcmp(block->kind, query.kind) != 0) continue;
        if (strcmp(query.status, "all") != 0 && strcmp(block->status, query.status) != 0) continue;
        result->rows[result->count++] = *block;
    }
    insertion_sort(result->rows, result->count, query.sort);
    if (query.limit > 0 && result->count > query.limit) result->count = query.limit;
    result->hint = query.hint;
    dom_first_empty(game->rows, game->cols, &game->registry, &result->empty_row, &result->empty_col);
    return true;
}

void srch_free(QueryResult *result) {
    free(result->rows);
    result->rows = NULL;
    result->count = 0;
}
