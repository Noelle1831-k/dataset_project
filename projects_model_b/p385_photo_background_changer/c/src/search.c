#include "common.h"

static const char * const FILTER_FIELDS[7] = {
    "bg_style", "state", "min_score", "max_score", "sort", "order", "limit"
};
static const char * const SORT_KEYS[3] = {"id", "score", "mask_px"};
static const char * const ORDERS[2] = {"asc", "desc"};

static int srch_compare(const Photo *left, const Photo *right, int sort_kind,
                        bool descending) {
    int cmp = 0;
    if (sort_kind == 0) {
        cmp = strcmp(left->photo_id, right->photo_id);
        return descending ? -cmp : cmp;
    }
    int64_t left_value = sort_kind == 1 ? left->score : left->mask_px;
    int64_t right_value = sort_kind == 1 ? right->score : right->mask_px;
    if (left_value < right_value) {
        cmp = -1;
    } else if (left_value > right_value) {
        cmp = 1;
    }
    if (cmp != 0) {
        return descending ? -cmp : cmp;
    }
    return strcmp(left->photo_id, right->photo_id);
}

StatusCode srch_filter(const Registry *registry, const ParsedLine *parsed,
                       int64_t *match_count, Photo *rows, int cap,
                       int *row_count) {
    StatusCode status = lex_check_keys(parsed, FILTER_FIELDS, 7);
    if (status != ST_OK) {
        return status;
    }
    int64_t min_score = 0;
    int64_t max_score = 10000;
    int64_t limit = 100;
    const char *text = lex_get(parsed, "min_score");
    if (text != NULL) {
        status = lex_decode_int(text, 0, 10000, &min_score);
        if (status != ST_OK) return status;
    }
    text = lex_get(parsed, "max_score");
    if (text != NULL) {
        status = lex_decode_int(text, 0, 10000, &max_score);
        if (status != ST_OK) return status;
    }
    if (min_score > max_score) {
        return ST_RANGE;
    }
    text = lex_get(parsed, "limit");
    if (text != NULL) {
        status = lex_decode_int(text, 0, 100, &limit);
        if (status != ST_OK) return status;
    }
    char style[16];
    char state[8];
    const bool has_style = lex_get(parsed, "bg_style") != NULL;
    const bool has_state = lex_get(parsed, "state") != NULL;
    if (has_style) {
        status = lex_decode_enum(lex_get(parsed, "bg_style"), BG_STYLES, 3,
                                 style, sizeof(style));
        if (status != ST_OK) return status;
    }
    if (has_state) {
        status = lex_decode_enum(lex_get(parsed, "state"), STATES, 2,
                                 state, sizeof(state));
        if (status != ST_OK) return status;
    }
    int sort_kind = 0;
    bool descending = false;
    char sort_buf[16];
    char order_buf[8];
    text = lex_get(parsed, "sort");
    if (text != NULL) {
        status = lex_decode_enum(text, SORT_KEYS, 3, sort_buf,
                                 sizeof(sort_buf));
        if (status != ST_OK) return status;
        if (strcmp(sort_buf, "score") == 0) sort_kind = 1;
        if (strcmp(sort_buf, "mask_px") == 0) sort_kind = 2;
    }
    text = lex_get(parsed, "order");
    if (text != NULL) {
        status = lex_decode_enum(text, ORDERS, 2, order_buf,
                                 sizeof(order_buf));
        if (status != ST_OK) return status;
        descending = strcmp(order_buf, "desc") == 0;
    }
    Photo all[MAX_PHOTOS];
    int total = reg_all(registry, all, MAX_PHOTOS);
    int64_t matched = 0;
    for (int index = 0; index < total; ++index) {
        const Photo *photo = &all[index];
        if (has_style && strcmp(photo->bg_style, style) != 0) continue;
        if (has_state && strcmp(photo->state, state) != 0) continue;
        if (photo->score < min_score || photo->score > max_score) continue;
        matched += 1;
        if (matched <= cap) {
            rows[matched - 1] = *photo;
        }
    }
    *match_count = matched;
    int count = matched < cap ? (int)matched : cap;
    for (int index = 1; index < count; ++index) {
        Photo key = rows[index];
        int slot = index;
        while (slot > 0 &&
               srch_compare(&rows[slot - 1], &key, sort_kind, descending) > 0) {
            rows[slot] = rows[slot - 1];
            slot -= 1;
        }
        rows[slot] = key;
    }
    if (limit < count) count = (int)limit;
    *row_count = count;
    return ST_OK;
}

void srch_row_line(const Photo *photo, char *out, size_t cap) {
    snprintf(out, cap, "ROW id=%s state=%s bg_style=%s score=%" PRId64
             " mask_px=%" PRId64, photo->photo_id, photo->state,
             photo->bg_style, photo->score, photo->mask_px);
}
