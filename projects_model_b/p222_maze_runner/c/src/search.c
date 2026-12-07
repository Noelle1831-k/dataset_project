#include "common.h"

#define QUERY_DEFAULT_LIMIT 200
#define QUERY_MAX_LIMIT 1000
#define QUERY_MAX_CELLS MAX_CELLS

static const char *const QUERY_KINDS[] = {"star", "wall", "open"};
static const char *const QUERY_SORTS[] = {"dist", "row", "col"};
static const char *const QUERY_KEYS[] = {"kind", "sort", "limit"};

typedef struct {
    int row;
    int col;
    int64_t distance;
} QueryCell;

static bool search_matches(const Registry *reg, const char *kind, int row,
                           int col) {
    CellKind cell = dom_cell_at(&reg->grid, row, col);
    if (strcmp(kind, "star") == 0) {
        return cell == CELL_STAR && reg_has_star(reg, row, col);
    }
    if (strcmp(kind, "wall") == 0) {
        return cell == CELL_WALL;
    }
    return cell == CELL_OPEN;
}

static int search_cmp_distance(const void *left, const void *right) {
    const QueryCell *a = (const QueryCell *)left;
    const QueryCell *b = (const QueryCell *)right;
    if (a->distance != b->distance) {
        return a->distance < b->distance ? -1 : 1;
    }
    if (a->row != b->row) {
        return a->row < b->row ? -1 : 1;
    }
    if (a->col != b->col) {
        return a->col < b->col ? -1 : 1;
    }
    return 0;
}

static int search_cmp_row(const void *left, const void *right) {
    const QueryCell *a = (const QueryCell *)left;
    const QueryCell *b = (const QueryCell *)right;
    if (a->row != b->row) {
        return a->row < b->row ? -1 : 1;
    }
    if (a->col != b->col) {
        return a->col < b->col ? -1 : 1;
    }
    return 0;
}

static int search_cmp_col(const void *left, const void *right) {
    const QueryCell *a = (const QueryCell *)left;
    const QueryCell *b = (const QueryCell *)right;
    if (a->col != b->col) {
        return a->col < b->col ? -1 : 1;
    }
    if (a->row != b->row) {
        return a->row < b->row ? -1 : 1;
    }
    return 0;
}

StatusCode srch_handle_query(const Registry *reg, const KeyValues *kv) {
    QueryCell cells[QUERY_MAX_CELLS];
    const char *kind_raw;
    const char *kind = NULL;
    const char *sort_raw;
    const char *sort = "dist";
    int64_t limit = QUERY_DEFAULT_LIMIT;
    int count = 0;
    int shown;
    int row;
    int col;
    int i;
    int (*compare)(const void *, const void *) = search_cmp_distance;
    if (!reg->ready) {
        lex_emit_error("NO_INIT");
        return ST_EMPTY;
    }
    if (lex_reject_unknown(kv, QUERY_KEYS, 3)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    kind_raw = lex_get(kv, "kind");
    if (!lex_parse_choice(kind_raw, QUERY_KINDS, 3, &kind)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    if (lex_has_key(kv, "sort")) {
        sort_raw = lex_get(kv, "sort");
        if (!lex_parse_choice(sort_raw, QUERY_SORTS, 3, &sort)) {
            lex_emit_error("BAD_ARG");
            return ST_BAD_ARG;
        }
    }
    if (lex_has_key(kv, "limit") &&
        !lex_parse_int(lex_get(kv, "limit"), 0, QUERY_MAX_LIMIT, &limit)) {
        lex_emit_error("BAD_ARG");
        return ST_BAD_ARG;
    }
    for (row = 0; row < reg->rows; row += 1) {
        for (col = 0; col < reg->cols; col += 1) {
            if (search_matches(reg, kind, row, col)) {
                cells[count].row = row;
                cells[count].col = col;
                cells[count].distance = dom_manhattan(reg->row, reg->col,
                                                      row, col);
                count += 1;
            }
        }
    }
    if (strcmp(sort, "row") == 0) {
        compare = search_cmp_row;
    } else if (strcmp(sort, "col") == 0) {
        compare = search_cmp_col;
    }
    qsort(cells, (size_t)count, sizeof(QueryCell), compare);
    shown = count;
    if (limit < (int64_t)shown) {
        shown = (int)limit;
    }
    for (i = 0; i < shown; i += 1) {
        printf("CELL r=%d c=%d kind=%s dist=%" PRId64 "\n", cells[i].row,
               cells[i].col, kind, cells[i].distance);
    }
    printf("OK QUERY count=%d\n", shown);
    return ST_OK;
}
