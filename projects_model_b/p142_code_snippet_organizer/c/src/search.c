#include "common.h"

int srch_matches(const Snippet *snip, const Query *query)
{
    if (query->has_lang && strcmp(snip->lang, query->lang) != 0) {
        return 0;
    }
    if (query->has_tag) {
        int found = 0;
        for (int index = 0; index < snip->tag_count; index++) {
            if (strcmp(snip->tags[index], query->tag) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    if (snip->score < query->low || snip->score > query->high) {
        return 0;
    }
    return 1;
}

static int row_before(const Snippet *left, const Snippet *right, const char *sort_key, int descending)
{
    if (strcmp(sort_key, "id") == 0) {
        int order = strcmp(left->id, right->id);
        return descending ? order > 0 : order < 0;
    }
    int64_t left_value = strcmp(sort_key, "size") == 0 ? left->size : left->score;
    int64_t right_value = strcmp(sort_key, "size") == 0 ? right->size : right->score;
    if (left_value != right_value) {
        return descending ? left_value > right_value : left_value < right_value;
    }
    return strcmp(left->id, right->id) < 0;
}

void srch_order(Snippet *rows, int n, const char *sort_key, const char *order)
{
    int descending = strcmp(order, "desc") == 0;
    for (int index = 1; index < n; index++) {
        Snippet hold = rows[index];
        int slot = index - 1;
        while (slot >= 0 && row_before(&hold, &rows[slot], sort_key, descending)) {
            rows[slot + 1] = rows[slot];
            slot--;
        }
        rows[slot + 1] = hold;
    }
}

void srch_filter(const Registry *reg, const Query *query, OutBuf *out)
{
    static Snippet picked[REGISTRY_MAX];
    int count = 0;
    int shown;
    for (int index = 0; index < REGISTRY_MAX; index++) {
        if (!reg->items[index].used) {
            continue;
        }
        if (srch_matches(&reg->items[index], query)) {
            picked[count] = reg->items[index];
            count++;
        }
    }
    srch_order(picked, count, query->sort_key, query->order);
    shown = count < query->limit ? count : query->limit;
    met_emit(out, "RESULT count=%d shown=%d", count, shown);
    for (int index = 0; index < shown; index++) {
        char row[OUT_LINE_MAX];
        dom_stamp(&picked[index], row, sizeof row);
        met_emit(out, "%d|%s", index + 1, row);
    }
}

void srch_leaderboard(const Registry *reg, int top, OutBuf *out)
{
    static Snippet rows[REGISTRY_MAX];
    int count = 0;
    int shown;
    for (int index = 0; index < REGISTRY_MAX; index++) {
        if (reg->items[index].used) {
            rows[count] = reg->items[index];
            count++;
        }
    }
    srch_order(rows, count, "score", "desc");
    shown = count < top ? count : top;
    met_emit(out, "LEADERBOARD k=%d n=%d", top, shown);
    for (int index = 0; index < shown; index++) {
        char row[OUT_LINE_MAX];
        dom_rank_row(&rows[index], row, sizeof row);
        met_emit(out, "%d|%s", index + 1, row);
    }
}
