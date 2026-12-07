#include "common.h"

static void copy_lower(char *out, size_t capacity, const char *text) {
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < capacity) {
        out[i] = (char)tolower((unsigned char)text[i]);
        i++;
    }
    out[i] = '\0';
}

static bool parse_optional(const LexedLine *line, const char *key,
                           int64_t low, int64_t high, int64_t *target) {
    const char *text = lex_value(line, key);
    return text == NULL || lex_parse_int(text, low, high, target);
}

static int compare_skill(const Skill *left, const Skill *right,
                         const char *sort, bool descending) {
    int result = 0;
    if (strcmp(sort, "id") == 0) {
        result = strcmp(left->id, right->id);
    } else {
        int64_t lv;
        int64_t rv;
        if (strcmp(sort, "score") == 0) {
            lv = dom_score_skill(left);
            rv = dom_score_skill(right);
        } else if (strcmp(sort, "attr") == 0) {
            lv = left->attr;
            rv = right->attr;
        } else if (strcmp(sort, "complexity") == 0) {
            lv = left->complexity;
            rv = right->complexity;
        } else {
            lv = left->progression;
            rv = right->progression;
        }
        if (lv < rv) {
            result = -1;
        } else if (lv > rv) {
            result = 1;
        } else {
            return strcmp(left->id, right->id);
        }
    }
    return descending ? -result : result;
}

static int compare_score_desc(const Skill *left, const Skill *right) {
    int64_t lv = dom_score_skill(left);
    int64_t rv = dom_score_skill(right);
    if (lv > rv) {
        return -1;
    }
    if (lv < rv) {
        return 1;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_query(const Registry *registry, const LexedLine *line,
                      Output *out) {
    static const char *allowed[] = {"mode", "min_attr", "max_complexity",
                                    "min_progression", "sort", "order", "limit"};
    if (!lex_only_keys(line, allowed, 7)) {
        return ST_BAD_ARG;
    }
    char mode[16];
    char sort[24];
    char order[8];
    const char *raw_mode = lex_value(line, "mode");
    const char *raw_sort = lex_value(line, "sort");
    const char *raw_order = lex_value(line, "order");
    copy_lower(mode, sizeof(mode), raw_mode == NULL ? "all" : raw_mode);
    copy_lower(sort, sizeof(sort), raw_sort == NULL ? "score" : raw_sort);
    copy_lower(order, sizeof(order), raw_order == NULL ? "desc" : raw_order);
    bool mode_ok = strcmp(mode, "all") == 0 || strcmp(mode, "ready") == 0 ||
                   strcmp(mode, "training") == 0 || strcmp(mode, "blocked") == 0;
    bool sort_ok = strcmp(sort, "id") == 0 || strcmp(sort, "score") == 0 ||
                   strcmp(sort, "attr") == 0 || strcmp(sort, "complexity") == 0 ||
                   strcmp(sort, "progression") == 0;
    bool order_ok = strcmp(order, "asc") == 0 || strcmp(order, "desc") == 0;
    if (!mode_ok || !sort_ok || !order_ok) {
        return ST_BAD_ARG;
    }
    int64_t min_attr = 0;
    int64_t max_complexity = 10;
    int64_t min_progression = 0;
    int64_t limit = 100;
    if (!parse_optional(line, "min_attr", 0, 100, &min_attr) ||
        !parse_optional(line, "max_complexity", 1, 10, &max_complexity) ||
        !parse_optional(line, "min_progression", 0, 100, &min_progression) ||
        !parse_optional(line, "limit", 1, 100, &limit)) {
        return ST_BAD_ARG;
    }
    const Skill *rows[MAX_SKILLS];
    int count = 0;
    for (int i = 0; i < registry->count; i++) {
        const Skill *skill = &registry->items[i];
        char band[16];
        copy_lower(band, sizeof(band), dom_band(dom_score_skill(skill)));
        if (strcmp(mode, "all") != 0 && strcmp(band, mode) != 0) {
            continue;
        }
        if (skill->attr < min_attr || skill->complexity > max_complexity ||
            skill->progression < min_progression) {
            continue;
        }
        rows[count++] = skill;
    }
    bool descending = strcmp(order, "desc") == 0;
    for (int i = 1; i < count; i++) {
        const Skill *key = rows[i];
        int j = i - 1;
        while (j >= 0 && compare_skill(rows[j], key, sort, descending) > 0) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = key;
    }
    int selected = count;
    if (selected > limit) {
        selected = (int)limit;
    }
    char line_out[OUT_WIDTH];
    snprintf(line_out, sizeof(line_out), "RESULT count=%d", selected);
    met_out_add(out, line_out);
    for (int i = 0; i < selected; i++) {
        char rendered[OUT_WIDTH];
        dom_render(rows[i], rendered, sizeof(rendered));
        met_out_add(out, rendered);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const LexedLine *line,
                            Output *out) {
    static const char *allowed[] = {"top"};
    if (!lex_only_keys(line, allowed, 1)) {
        return ST_BAD_ARG;
    }
    const char *raw_top = lex_value(line, "top");
    int64_t top = 0;
    if (raw_top == NULL || !lex_parse_int(raw_top, 1, 100, &top)) {
        return ST_BAD_ARG;
    }
    const Skill *rows[MAX_SKILLS];
    int count = 0;
    for (int i = 0; i < registry->count; i++) {
        rows[count++] = &registry->items[i];
    }
    for (int i = 1; i < count; i++) {
        const Skill *key = rows[i];
        int j = i - 1;
        while (j >= 0 && compare_score_desc(rows[j], key) > 0) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = key;
    }
    int selected = count;
    if (selected > top) {
        selected = (int)top;
    }
    char line_out[OUT_WIDTH];
    for (int i = 0; i < selected; i++) {
        int64_t score = dom_score_skill(rows[i]);
        snprintf(line_out, sizeof(line_out),
                 "RANK %d %s score=%" PRId64 " status=%s",
                 i + 1, rows[i]->id, score, dom_band(score));
        met_out_add(out, line_out);
    }
    return ST_OK;
}
