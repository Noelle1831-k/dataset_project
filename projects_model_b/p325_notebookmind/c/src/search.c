#include "common.h"

static int srch_decode(const Field *fields, int nfields, const char *const *required,
                       int req_count, const char *const *optional, int opt_count,
                       FieldMap *data, const char **error) {
    const char *allowed[MAX_FIELDS];
    int allowed_count = 0;
    for (int i = 0; i < req_count; i += 1) {
        allowed[allowed_count++] = required[i];
    }
    for (int i = 0; i < opt_count; i += 1) {
        allowed[allowed_count++] = optional[i];
    }
    if (!lex_gather(fields, nfields, allowed, allowed_count, data)) {
        *error = "SYNTAX";
        return 0;
    }
    for (int i = 0; i < req_count; i += 1) {
        if (!lex_has(data, required[i])) {
            *error = "ARG";
            return 0;
        }
    }
    return 1;
}

static int compare_ideas(const Idea *left, const Idea *right, const char *sort_key,
                         bool descending) {
    int primary = 0;
    if (strcmp(sort_key, "id") == 0) {
        primary = strcmp(left->id, right->id);
    } else if (strcmp(sort_key, "label") == 0) {
        primary = strcmp(left->label, right->label);
    } else if (strcmp(sort_key, "seq") == 0) {
        primary = left->seq < right->seq ? -1 : left->seq > right->seq ? 1 : 0;
    } else {
        primary = left->weight < right->weight ? -1 :
                  left->weight > right->weight ? 1 : 0;
    }
    if (primary != 0) {
        return descending ? -primary : primary;
    }
    return strcmp(left->id, right->id);
}

void srch_order_ideas(Idea *rows, int count, const char *sort_key, bool descending) {
    for (int i = 1; i < count; i += 1) {
        Idea key = rows[i];
        int j = i - 1;
        while (j >= 0 && compare_ideas(&rows[j], &key, sort_key, descending) > 0) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

void srch_run_find(const Registry *reg, const Field *fields, int nfields, Output *out) {
    const char *required[] = {"nb"};
    const char *optional[] = {"page", "tool", "color", "label", "min", "max",
                              "sort", "dir", "limit"};
    FieldMap data;
    const char *error = NULL;
    if (!srch_decode(fields, nfields, required, 1, optional, 9, &data, &error)) {
        out_error(out, error, NULL);
        return;
    }
    const char *nb = lex_get(&data, "nb");
    if (!lex_valid_id(nb)) {
        out_error(out, "ARG", NULL);
        return;
    }
    if (reg_notebook(reg, nb) == NULL) {
        out_push(out, "ERR NOTFOUND id=%s", nb);
        return;
    }
    if (lex_has(&data, "page")) {
        const char *page_id = lex_get(&data, "page");
        if (!lex_valid_id(page_id)) {
            out_error(out, "ARG", NULL);
            return;
        }
        const Page *page = reg_page(reg, page_id);
        if (page == NULL || strcmp(page->nb, nb) != 0) {
            out_push(out, "ERR NOTFOUND id=%s", page_id);
            return;
        }
    }
    if (lex_has(&data, "tool") && !dom_tool_valid(lex_get(&data, "tool"))) {
        out_push(out, "ERR TOOL tool=%s", lex_get(&data, "tool"));
        return;
    }
    if (lex_has(&data, "color") && !dom_color_valid(lex_get(&data, "color"))) {
        out_push(out, "ERR COLOR color=%s", lex_get(&data, "color"));
        return;
    }
    if (lex_has(&data, "label") && !lex_valid_label(lex_get(&data, "label"))) {
        out_error(out, "ARG", NULL);
        return;
    }
    int64_t low = WEIGHT_MIN;
    int64_t high = WEIGHT_MAX;
    int64_t parsed = 0;
    if (lex_has(&data, "min")) {
        if (lex_parse_i64(lex_get(&data, "min"), &parsed) != ST_OK) {
            out_error(out, "ARG", NULL);
            return;
        }
        low = parsed;
    }
    if (lex_has(&data, "max")) {
        if (lex_parse_i64(lex_get(&data, "max"), &parsed) != ST_OK) {
            out_error(out, "ARG", NULL);
            return;
        }
        high = parsed;
    }
    if (!lex_in_range(low, WEIGHT_MIN, WEIGHT_MAX) ||
        !lex_in_range(high, WEIGHT_MIN, WEIGHT_MAX) || low > high) {
        out_error(out, "ARG", NULL);
        return;
    }
    const char *sort_key = lex_has(&data, "sort") ? lex_get(&data, "sort") : "weight";
    if (strcmp(sort_key, "weight") != 0 && strcmp(sort_key, "id") != 0 &&
        strcmp(sort_key, "label") != 0 && strcmp(sort_key, "seq") != 0) {
        out_error(out, "ARG", NULL);
        return;
    }
    const char *direction = lex_has(&data, "dir") ? lex_get(&data, "dir") : "asc";
    if (strcmp(direction, "asc") != 0 && strcmp(direction, "desc") != 0) {
        out_error(out, "ARG", NULL);
        return;
    }
    int64_t limit = FIND_LIMIT_DEFAULT;
    if (lex_has(&data, "limit")) {
        if (lex_parse_i64(lex_get(&data, "limit"), &limit) != ST_OK) {
            out_error(out, "ARG", NULL);
            return;
        }
    }
    if (!lex_in_range(limit, LIMIT_MIN, LIMIT_MAX)) {
        out_error(out, "ARG", NULL);
        return;
    }
    Idea all[IDEA_CAP];
    int total = reg_ideas_of(reg, nb, all, IDEA_CAP);
    Idea matched[IDEA_CAP];
    int matched_count = 0;
    for (int i = 0; i < total; i += 1) {
        const Idea *idea = &all[i];
        if (lex_has(&data, "page") && strcmp(idea->page, lex_get(&data, "page")) != 0) {
            continue;
        }
        if (lex_has(&data, "tool") && strcmp(idea->tool, lex_get(&data, "tool")) != 0) {
            continue;
        }
        if (lex_has(&data, "color") && strcmp(idea->color, lex_get(&data, "color")) != 0) {
            continue;
        }
        if (lex_has(&data, "label") && strcmp(idea->label, lex_get(&data, "label")) != 0) {
            continue;
        }
        if (idea->weight < low || idea->weight > high) {
            continue;
        }
        matched[matched_count] = *idea;
        matched_count += 1;
    }
    srch_order_ideas(matched, matched_count, sort_key, strcmp(direction, "desc") == 0);
    int shown = (int)(limit < matched_count ? limit : matched_count);
    met_format_find(out, nb, total, matched_count, matched, shown);
}

int srch_page_ladder(const Registry *reg, const char *nb, PageScore *rows, int max) {
    Page pages[PAGE_CAP];
    int page_count = reg_pages_of(reg, nb, pages, PAGE_CAP);
    int count = 0;
    for (int i = 0; i < page_count && count < max; i += 1) {
        Idea ideas[PAGE_IDEA_CAP];
        int idea_count = reg_page_ideas(reg, pages[i].id, ideas, PAGE_IDEA_CAP);
        int64_t score = 0;
        for (int j = 0; j < idea_count; j += 1) {
            score += ideas[j].weight;
        }
        PageScore *row = &rows[count];
        snprintf(row->page_id, sizeof(row->page_id), "%s", pages[i].id);
        row->score = score;
        row->count = idea_count;
        row->order = pages[i].order;
        count += 1;
    }
    for (int i = 1; i < count; i += 1) {
        PageScore key = rows[i];
        int j = i - 1;
        while (j >= 0 && (rows[j].score < key.score ||
               (rows[j].score == key.score && rows[j].order > key.order) ||
               (rows[j].score == key.score && rows[j].order == key.order &&
                strcmp(rows[j].page_id, key.page_id) > 0))) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
    return count;
}

void srch_run_board(const Registry *reg, const Field *fields, int nfields, Output *out) {
    const char *required[] = {"nb"};
    const char *optional[] = {"k"};
    FieldMap data;
    const char *error = NULL;
    if (!srch_decode(fields, nfields, required, 1, optional, 1, &data, &error)) {
        out_error(out, error, NULL);
        return;
    }
    const char *nb = lex_get(&data, "nb");
    if (!lex_valid_id(nb)) {
        out_error(out, "ARG", NULL);
        return;
    }
    if (reg_notebook(reg, nb) == NULL) {
        out_push(out, "ERR NOTFOUND id=%s", nb);
        return;
    }
    int64_t width = BOARD_WIDTH_DEFAULT;
    if (lex_has(&data, "k")) {
        if (lex_parse_i64(lex_get(&data, "k"), &width) != ST_OK ||
            !lex_in_range(width, 1, BOARD_K_MAX)) {
            out_error(out, "ARG", NULL);
            return;
        }
    }
    Idea all[IDEA_CAP];
    int total = reg_ideas_of(reg, nb, all, IDEA_CAP);
    int64_t weights[IDEA_CAP];
    for (int i = 0; i < total; i += 1) {
        weights[i] = all[i].weight;
    }
    Rollup summary = met_rollup(weights, total);
    PageScore pages[PAGE_CAP];
    int ladder_count = srch_page_ladder(reg, nb, pages, PAGE_CAP);
    met_format_board(out, nb, pages, ladder_count, &summary, width);
}
