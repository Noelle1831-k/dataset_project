#include "common.h"

enum SortMode { SORT_SCORE = 0, SORT_VALUE = 1, SORT_RISK = 2, SORT_ID = 3 };

static bool srch_uint(const Fields *fields, const char *key,
                      const char *fallback, int low, int high, int *out,
                      char *error, size_t cap) {
    const char *text = lex_field(fields, key);
    LexError detail;
    if (text == NULL) {
        text = fallback;
    }
    if (!lex_decode_uint(text, key, low, high, out, &detail)) {
        snprintf(error, cap, "ERR ARG field=%s", detail.field);
        return false;
    }
    return true;
}

static bool srch_kind(const char *text, bool *all_kinds, Kind *kind,
                      char *lowered) {
    int index;
    if (text == NULL || strlen(text) >= 16) {
        return false;
    }
    for (index = 0; text[index] != '\0'; ++index) {
        lowered[index] = (char)tolower((unsigned char)text[index]);
    }
    lowered[index] = '\0';
    if (strcmp(lowered, "all") == 0) {
        *all_kinds = true;
        return true;
    }
    return dom_parse_kind(lowered, kind);
}

static bool srch_before(const Tile *left, const Tile *right,
                        const Registry *registry, int mode) {
    int64_t left_value;
    int64_t right_value;
    if (mode == SORT_ID) {
        return strcmp(left->id, right->id) < 0;
    }
    if (mode == SORT_VALUE) {
        left_value = left->value;
        right_value = right->value;
    } else if (mode == SORT_RISK) {
        left_value = left->risk;
        right_value = right->risk;
    } else {
        left_value = dom_score(left, reg_degree(registry, left->id));
        right_value = dom_score(right, reg_degree(registry, right->id));
    }
    if (left_value != right_value) {
        return left_value > right_value;
    }
    return strcmp(left->id, right->id) < 0;
}

bool srch_query(const Registry *registry, const Fields *fields,
                LineList *lines, char *error, size_t cap) {
    const char *kind_text = lex_field(fields, "kind");
    const char *sort_text = lex_field(fields, "sort");
    char lowered_kind[16];
    char lowered_sort[16];
    char rendered[LEX_LINE_CAP];
    Kind kind = KIND_ROOM;
    Kind wanted;
    bool all_kinds = false;
    int index;
    int sort_index;
    int minimum;
    int maximum;
    int limit;
    int mode = SORT_SCORE;
    int selected_count = 0;
    int shown;
    const Tile **selected;
    lowered_kind[0] = '\0';
    if (kind_text == NULL) {
        all_kinds = true;
    } else if (srch_kind(kind_text, &all_kinds, &wanted, lowered_kind)) {
        if (!all_kinds) {
            kind = wanted;
        }
    } else {
        snprintf(error, cap, "ERR KIND K=%s", lowered_kind);
        return false;
    }
    if (!srch_uint(fields, "min_value", "0", 0, 1000, &minimum, error, cap) ||
        !srch_uint(fields, "max_risk", "100", 0, 100, &maximum, error, cap) ||
        !srch_uint(fields, "top", "10", 1, 50, &limit, error, cap)) {
        return false;
    }
    if (sort_text == NULL) {
        mode = SORT_SCORE;
    } else if (strlen(sort_text) < sizeof(lowered_sort)) {
        for (sort_index = 0; sort_text[sort_index] != '\0'; ++sort_index) {
            lowered_sort[sort_index] =
                (char)tolower((unsigned char)sort_text[sort_index]);
        }
        lowered_sort[sort_index] = '\0';
        if (strcmp(lowered_sort, "score") == 0) {
            mode = SORT_SCORE;
        } else if (strcmp(lowered_sort, "value") == 0) {
            mode = SORT_VALUE;
        } else if (strcmp(lowered_sort, "risk") == 0) {
            mode = SORT_RISK;
        } else if (strcmp(lowered_sort, "id") == 0) {
            mode = SORT_ID;
        } else {
            snprintf(error, cap, "ERR ARG field=sort");
            return false;
        }
    } else {
        snprintf(error, cap, "ERR ARG field=sort");
        return false;
    }
    selected = (const Tile **)malloc(
        sizeof(const Tile *) * (size_t)(registry->tile_count > 0 ?
                                        registry->tile_count : 1));
    if (selected == NULL) {
        snprintf(error, cap, "ERR SYNTAX");
        return false;
    }
    for (index = 0; index < registry->tile_count; ++index) {
        const Tile *tile = &registry->tiles[index];
        if (!all_kinds && tile->kind != kind) {
            continue;
        }
        if (tile->value < minimum || tile->risk > maximum) {
            continue;
        }
        selected[selected_count] = tile;
        selected_count += 1;
    }
    for (index = 1; index < selected_count; ++index) {
        const Tile *key = selected[index];
        int position = index;
        while (position > 0 &&
               srch_before(key, selected[position - 1], registry, mode)) {
            selected[position] = selected[position - 1];
            position -= 1;
        }
        selected[position] = key;
    }
    shown = selected_count < limit ? selected_count : limit;
    lex_lines_add(lines, "RESULT count=%d shown=%d", selected_count, shown);
    for (index = 0; index < shown; ++index) {
        const Tile *tile = selected[index];
        dom_label(tile, reg_degree(registry, tile->id), rendered,
                  sizeof(rendered));
        lex_lines_add(lines, "%s", rendered);
    }
    free(selected);
    return true;
}
