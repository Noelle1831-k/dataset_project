#include "common.h"

static bool is_text_field(const char *field) {
    return strcmp(field, "id") == 0 || strcmp(field, "style") == 0 ||
           strcmp(field, "color") == 0 || strcmp(field, "band") == 0;
}

static bool is_field(const char *field) {
    if (is_text_field(field)) return true;
    return strcmp(field, "bpm") == 0 || strcmp(field, "duration") == 0 ||
           strcmp(field, "zoom") == 0 || strcmp(field, "score") == 0 ||
           strcmp(field, "peak") == 0 || strcmp(field, "energy") == 0 ||
           strcmp(field, "complexity") == 0 || strcmp(field, "low") == 0 ||
           strcmp(field, "mid") == 0 || strcmp(field, "high") == 0;
}

static i64 numeric_value(const Visual *row, const char *field) {
    if (strcmp(field, "bpm") == 0) return row->bpm;
    if (strcmp(field, "duration") == 0) return row->duration;
    if (strcmp(field, "zoom") == 0) return row->zoom;
    if (strcmp(field, "score") == 0) return row->score;
    if (strcmp(field, "peak") == 0) return row->peak;
    if (strcmp(field, "energy") == 0) return row->energy;
    if (strcmp(field, "complexity") == 0) return row->complexity;
    if (strcmp(field, "low") == 0) return row->low;
    if (strcmp(field, "mid") == 0) return row->mid;
    return row->high;
}

StatusCode srch_parse_query(const TokenList *tokens, int start, Query *out) {
    if (tokens->count <= start) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    char field[24];
    char op[4];
    char value[LEX_MAX_TOKEN + 1];
    StatusCode status = lex_predicate(tokens->items[start], field, sizeof(field),
                                      op, sizeof(op), value, sizeof(value));
    if (status != ST_OK) return status;
    if (!is_field(field)) return ST_BAD_ARG;
    KvList modifiers;
    status = lex_parse_kv_list(tokens, start + 1, &modifiers);
    if (status != ST_OK) return status;
    for (int index = 0; index < modifiers.count; ++index) {
        if (strcmp(modifiers.keys[index], "limit") != 0 &&
            strcmp(modifiers.keys[index], "sort") != 0 &&
            strcmp(modifiers.keys[index], "order") != 0) {
            return ST_BAD_ARG;
        }
    }
    int index = lex_kv_index(&modifiers, "limit");
    i64 limit = 0;
    if (index >= 0) {
        status = lex_int(modifiers.values[index], 0, 100, &limit);
        if (status != ST_OK) return status;
    }
    index = lex_kv_index(&modifiers, "sort");
    const char *sort_field = index >= 0 ? modifiers.values[index] : "id";
    if (!is_field(sort_field) || strlen(sort_field) >= sizeof(out->sort)) {
        return ST_BAD_ARG;
    }
    strcpy(out->sort, sort_field);
    index = lex_kv_index(&modifiers, "order");
    const char *order = index >= 0 ? modifiers.values[index] : "asc";
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return ST_BAD_ARG;
    }
    strcpy(out->field, field);
    strcpy(out->op, op);
    strcpy(out->order, order);
    out->limit = limit;
    if (is_text_field(field)) {
        if (strcmp(op, "==") != 0 && strcmp(op, "!=") != 0) return ST_BAD_ARG;
        strcpy(out->text, value);
    } else {
        status = lex_int(value, -1000000000, 1000000000, &out->value);
        if (status != ST_OK) return status;
    }
    return ST_OK;
}

static bool matches(const Visual *row, const Query *query) {
    if (is_text_field(query->field)) {
        const char *left = row->id;
        if (strcmp(query->field, "style") == 0) left = row->style;
        else if (strcmp(query->field, "color") == 0) left = row->color;
        else if (strcmp(query->field, "band") == 0) left = row->band;
        bool equal = strcmp(left, query->text) == 0;
        return strcmp(query->op, "==") == 0 ? equal : !equal;
    }
    i64 left = numeric_value(row, query->field);
    if (strcmp(query->op, "==") == 0) return left == query->value;
    if (strcmp(query->op, "!=") == 0) return left != query->value;
    if (strcmp(query->op, "<") == 0) return left < query->value;
    if (strcmp(query->op, "<=") == 0) return left <= query->value;
    if (strcmp(query->op, ">") == 0) return left > query->value;
    return left >= query->value;
}

static int compare_primary(const Visual *left, const Visual *right,
                           const char *field) {
    if (strcmp(field, "id") == 0) {
        int result = strcmp(left->id, right->id);
        return result < 0 ? -1 : (result > 0 ? 1 : 0);
    }
    if (strcmp(field, "style") == 0) {
        int result = strcmp(left->style, right->style);
        return result < 0 ? -1 : (result > 0 ? 1 : 0);
    }
    if (strcmp(field, "color") == 0) {
        int result = strcmp(left->color, right->color);
        return result < 0 ? -1 : (result > 0 ? 1 : 0);
    }
    if (strcmp(field, "band") == 0) {
        int result = strcmp(left->band, right->band);
        return result < 0 ? -1 : (result > 0 ? 1 : 0);
    }
    i64 a = numeric_value(left, field);
    i64 b = numeric_value(right, field);
    return a < b ? -1 : (a > b ? 1 : 0);
}

static bool comes_before(const Visual *left, const Visual *right,
                         const Query *query) {
    int primary = compare_primary(left, right, query->sort);
    if (primary != 0) {
        return strcmp(query->order, "desc") == 0 ? primary > 0 : primary < 0;
    }
    return strcmp(left->id, right->id) < 0;
}

StatusCode srch_select(const Registry *reg, const Query *query, Visual **rows,
                       size_t *count) {
    *rows = NULL;
    *count = 0;
    size_t total = 0;
    Track *tracks = reg_sorted_alloc(reg, &total);
    if (total > 0 && tracks == NULL) return ST_UNKNOWN;
    Visual *selected = NULL;
    size_t chosen = 0;
    if (total > 0) {
        selected = (Visual *)malloc(total * sizeof(Visual));
        if (selected == NULL) {
            free(tracks);
            return ST_UNKNOWN;
        }
    }
    for (size_t index = 0; index < total; ++index) {
        Visual row = met_view(&tracks[index]);
        if (matches(&row, query)) selected[chosen++] = row;
    }
    for (size_t index = 1; index < chosen; ++index) {
        Visual key = selected[index];
        size_t position = index;
        while (position > 0 && comes_before(&key, &selected[position - 1], query)) {
            selected[position] = selected[position - 1];
            --position;
        }
        selected[position] = key;
    }
    if (query->limit > 0 && (i64)chosen > query->limit) {
        chosen = (size_t)query->limit;
    }
    free(tracks);
    *rows = selected;
    *count = chosen;
    return ST_OK;
}
