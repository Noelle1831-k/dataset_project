#include "common.h"

static int compare_score_rank(const void *left, const void *right) {
    const Entity *a = (const Entity *)left;
    const Entity *b = (const Entity *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    return strcmp(a->ident, b->ident);
}

static int compare_area_rank(const void *left, const void *right) {
    const Entity *a = (const Entity *)left;
    const Entity *b = (const Entity *)right;
    int64_t area_a = (int64_t)a->width * a->height;
    int64_t area_b = (int64_t)b->width * b->height;
    if (area_a != area_b) return area_a > area_b ? -1 : 1;
    return strcmp(a->ident, b->ident);
}

static int predicate_index(const char *key) {
    static const char *names[] = {
        "state", "style", "filter", "min_width", "max_width",
        "min_height", "max_height", "min_score", "max_score"
    };
    int i;
    for (i = 0; i < 9; i++) {
        if (strcmp(key, names[i]) == 0) return i;
    }
    return -1;
}

static bool matches(const Entity *item, const char *state, const char *style,
                    const char *filter_name, const bool *has_number,
                    const int64_t *numbers) {
    if (state[0] != '\0' && strcmp(item->state, state) != 0) return false;
    if (style[0] != '\0' && strcmp(item->style, style) != 0) return false;
    if (filter_name[0] != '\0' && strcmp(item->filter_name, filter_name) != 0) return false;
    if (has_number[0] && item->width < numbers[0]) return false;
    if (has_number[1] && item->width > numbers[1]) return false;
    if (has_number[2] && item->height < numbers[2]) return false;
    if (has_number[3] && item->height > numbers[3]) return false;
    if (has_number[4] && item->score < numbers[4]) return false;
    if (has_number[5] && item->score > numbers[5]) return false;
    return true;
}

StatusCode srch_filter(const Registry *reg, const TokenRow *args, int n,
                       OutputLine *lines, int max_lines, int *line_count) {
    bool seen[9] = {false, false, false, false, false, false, false, false, false};
    bool has_number[6] = {false, false, false, false, false, false};
    int64_t numbers[6] = {0, 0, 0, 0, 0, 0};
    char state[8] = "";
    char style[8] = "";
    char filter_name[8] = "";
    Entity selected[MAX_ENTITIES];
    int selected_count = 0;
    int i;
    *line_count = 0;
    for (i = 0; i < n; i++) {
        KeyValue pair = lex_parse_key_value(args[i]);
        int index;
        if (!pair.ok) return ST_BAD_ARG;
        index = predicate_index(pair.key);
        if (index < 0 || seen[index]) return ST_BAD_ARG;
        seen[index] = true;
        if (index == 0) {
            if (strcmp(pair.value, "DRAFT") != 0 && strcmp(pair.value, "READY") != 0) {
                return ST_BAD_ARG;
            }
            snprintf(state, sizeof(state), "%s", pair.value);
        } else if (index == 1) {
            if (strcmp(pair.value, "CLEAN") != 0 && strcmp(pair.value, "BOLD") != 0
                && strcmp(pair.value, "VIVID") != 0) return ST_BAD_ARG;
            snprintf(style, sizeof(style), "%s", pair.value);
        } else if (index == 2) {
            if (strcmp(pair.value, "NONE") != 0 && strcmp(pair.value, "WARM") != 0
                && strcmp(pair.value, "COOL") != 0
                && strcmp(pair.value, "MONO") != 0) return ST_BAD_ARG;
            snprintf(filter_name, sizeof(filter_name), "%s", pair.value);
        } else {
            int slot = index - 3;
            int64_t ceiling = index >= 7 ? 10000 : 4096;
            if (!lex_parse_int(pair.value, &numbers[slot])
                || !lex_in_range(numbers[slot], 0, ceiling)) {
                return ST_BAD_ARG;
            }
            has_number[slot] = true;
        }
    }
    {
        Entity ordered[MAX_ENTITIES];
        int total = reg_ordered(reg, ordered, MAX_ENTITIES);
        for (i = 0; i < total; i++) {
            if (matches(&ordered[i], state, style, filter_name, has_number, numbers)) {
                selected[selected_count++] = ordered[i];
            }
        }
    }
    if (selected_count == 0) return ST_EMPTY;
    qsort(selected, (size_t)selected_count, sizeof(Entity), compare_score_rank);
    if (selected_count > max_lines) selected_count = max_lines;
    for (i = 0; i < selected_count; i++) {
        met_item_line(&selected[i], lines[i], LINE_CAP);
    }
    *line_count = selected_count;
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *reg, const TokenRow *args, int n,
                            OutputLine *lines, int max_lines, int *line_count) {
    int64_t limit = 0;
    char sort_key[8] = "score";
    Entity ready[MAX_ENTITIES];
    int ready_count = 0;
    int output_count;
    int i;
    *line_count = 0;
    if (n == 0 || n > 2) return ST_SYNTAX;
    if (!lex_parse_int(args[0], &limit) || !lex_in_range(limit, 1, 50)) {
        return ST_BAD_ARG;
    }
    if (n == 2) {
        KeyValue pair = lex_parse_key_value(args[1]);
        if (!pair.ok || strcmp(pair.key, "sort") != 0
            || (strcmp(pair.value, "score") != 0 && strcmp(pair.value, "area") != 0)) {
            return ST_BAD_ARG;
        }
        snprintf(sort_key, sizeof(sort_key), "%s", pair.value);
    }
    {
        Entity ordered[MAX_ENTITIES];
        int total = reg_ordered(reg, ordered, MAX_ENTITIES);
        for (i = 0; i < total; i++) {
            if (strcmp(ordered[i].state, "READY") == 0) {
                ready[ready_count++] = ordered[i];
            }
        }
    }
    if (ready_count == 0) return ST_EMPTY;
    if (strcmp(sort_key, "score") == 0) {
        qsort(ready, (size_t)ready_count, sizeof(Entity), compare_score_rank);
    } else {
        qsort(ready, (size_t)ready_count, sizeof(Entity), compare_area_rank);
    }
    output_count = (int)limit < ready_count ? (int)limit : ready_count;
    if (output_count > max_lines) output_count = max_lines;
    for (i = 0; i < output_count; i++) {
        int64_t area = (int64_t)ready[i].width * ready[i].height;
        snprintf(lines[i], LINE_CAP, "RANK rank=%d id=%s score=%d area=%" PRId64,
                 i + 1, ready[i].ident, ready[i].score, area);
    }
    *line_count = output_count;
    return ST_OK;
}
