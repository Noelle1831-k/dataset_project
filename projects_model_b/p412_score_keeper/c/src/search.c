#include "common.h"

static bool valid_filter_keys(const Args *args) {
    for (int index = 0; index < args->count; ++index) {
        const char *key = args->items[index].key;
        if (strcmp(key, "min_score") != 0 && strcmp(key, "max_score") != 0 &&
            strcmp(key, "sort") != 0 && strcmp(key, "order") != 0 &&
            strcmp(key, "limit") != 0) {
            return false;
        }
    }
    return true;
}

static int filter_compare(const Team *left, const Team *right,
                          const char *sort_key, const char *order) {
    if (strcmp(sort_key, "name") == 0) {
        int cmp = strcmp(left->team, right->team);
        return strcmp(order, "desc") == 0 ? -cmp : cmp;
    }
    int64_t left_value = strcmp(sort_key, "score") == 0 ? left->score : left->ticks;
    int64_t right_value = strcmp(sort_key, "score") == 0 ? right->score : right->ticks;
    if (left_value != right_value) {
        int cmp = left_value < right_value ? -1 : 1;
        return strcmp(order, "desc") == 0 ? -cmp : cmp;
    }
    return strcmp(left->team, right->team);
}

static int leaderboard_compare(const Team *left, const Team *right) {
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->ticks != right->ticks) {
        return left->ticks > right->ticks ? -1 : 1;
    }
    return strcmp(left->team, right->team);
}

static void insertion_sort(const Team **rows, int count, const char *sort_key,
                           const char *order, bool leaderboard) {
    for (int index = 1; index < count; ++index) {
        const Team *item = rows[index];
        int position = index - 1;
        while (position >= 0) {
            int cmp = leaderboard ? leaderboard_compare(rows[position], item)
                                  : filter_compare(rows[position], item, sort_key, order);
            if (cmp <= 0) {
                break;
            }
            rows[position + 1] = rows[position];
            position -= 1;
        }
        rows[position + 1] = item;
    }
}

void srch_filter(const Registry *reg, const Args *args, LineBuffer *out) {
    if (!valid_filter_keys(args)) {
        lb_add(out, "ERR ARG");
        return;
    }
    const char *low_text = args_get(args, "min_score");
    const char *high_text = args_get(args, "max_score");
    const char *limit_text = args_get(args, "limit");
    const char *sort_key = args_get(args, "sort");
    const char *order = args_get(args, "order");
    if (low_text == NULL) {
        low_text = "0";
    }
    if (high_text == NULL) {
        high_text = "1000000";
    }
    if (limit_text == NULL) {
        limit_text = "64";
    }
    if (sort_key == NULL) {
        sort_key = "name";
    }
    if (order == NULL) {
        order = "asc";
    }
    int64_t low = 0;
    int64_t high = 0;
    int64_t limit = 0;
    if (!lex_parse_int(low_text, 0, MAX_SCORE, &low) ||
        !lex_parse_int(high_text, 0, MAX_SCORE, &high) ||
        !lex_parse_int(limit_text, 0, MAX_TEAMS, &limit)) {
        lb_add(out, "ERR ARG");
        return;
    }
    if (low > high) {
        lb_add(out, "ERR ARG");
        return;
    }
    if (strcmp(sort_key, "name") != 0 && strcmp(sort_key, "score") != 0 &&
        strcmp(sort_key, "ticks") != 0) {
        lb_add(out, "ERR ARG");
        return;
    }
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        lb_add(out, "ERR ARG");
        return;
    }
    const Team *rows[MAX_TEAMS];
    int count = reg_collect(reg, rows, MAX_TEAMS);
    int kept = 0;
    for (int index = 0; index < count; ++index) {
        if (rows[index]->score >= low && rows[index]->score <= high) {
            rows[kept] = rows[index];
            kept += 1;
        }
    }
    insertion_sort(rows, kept, sort_key, order, false);
    int visible = kept;
    if (limit < (int64_t)visible) {
        visible = (int)limit;
    }
    for (int index = 0; index < visible; ++index) {
        lb_add(out, "TEAM team=%s score=%" PRId64 " ticks=%" PRId64 " updates=%" PRId64,
               rows[index]->team, rows[index]->score, rows[index]->ticks,
               rows[index]->updates);
    }
    lb_add(out, "FILTER count=%d", visible);
}

void srch_leaderboard(const Registry *reg, const Args *args, LineBuffer *out) {
    for (int index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, "top") != 0) {
            lb_add(out, "ERR ARG");
            return;
        }
    }
    const char *top_text = args_get(args, "top");
    if (top_text == NULL) {
        top_text = "3";
    }
    int64_t top = 0;
    if (!lex_parse_int(top_text, 1, MAX_TEAMS, &top)) {
        lb_add(out, "ERR ARG");
        return;
    }
    const Team *rows[MAX_TEAMS];
    int count = reg_collect(reg, rows, MAX_TEAMS);
    insertion_sort(rows, count, NULL, NULL, true);
    int visible = count;
    if (top < (int64_t)visible) {
        visible = (int)top;
    }
    for (int index = 0; index < visible; ++index) {
        lb_add(out, "RANK rank=%d team=%s score=%" PRId64 " ticks=%" PRId64,
               index + 1, rows[index]->team, rows[index]->score, rows[index]->ticks);
    }
    lb_add(out, "LEADERBOARD count=%d", visible);
}
