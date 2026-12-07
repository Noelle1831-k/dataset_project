#include "common.h"

static int srch_compare(const Entry *left, const Entry *right,
                        const char *sort_key, bool descending)
{
    int result = 0;
    if (strcmp(sort_key, "title") == 0) {
        result = strcmp(left->title, right->title);
    } else if (strcmp(sort_key, "progress") == 0) {
        int64_t a = dom_entry_pct(left);
        int64_t b = dom_entry_pct(right);
        if (a != b) {
            result = a < b ? -1 : 1;
        } else if (left->pages != right->pages) {
            result = left->pages < right->pages ? -1 : 1;
        }
    } else {
        result = strcmp(left->book, right->book);
    }
    if (result != 0) {
        if (descending) {
            result = -result;
        }
        return result;
    }
    return strcmp(left->book, right->book);
}

int srch_filter(Registry *registry, const char *user, const int *state,
                int64_t minimum, const char *sort_key, bool descending,
                Entry **out, int capacity)
{
    int count = 0;
    int i;
    for (i = 0; i < MAX_ENTRIES; ++i) {
        Entry *entry = &registry->entries[i];
        if (!entry->used || strcmp(entry->user, user) != 0) {
            continue;
        }
        if (state != NULL && entry->status != *state) {
            continue;
        }
        if (entry->pages < minimum) {
            continue;
        }
        if (count >= capacity) {
            break;
        }
        out[count++] = entry;
    }
    for (i = 1; i < count; ++i) {
        Entry *key = out[i];
        int j = i - 1;
        while (j >= 0 && srch_compare(out[j], key, sort_key, descending) > 0) {
            out[j + 1] = out[j];
            --j;
        }
        out[j + 1] = key;
    }
    return count;
}

static int srch_rank_compare(const RankRow *left, const RankRow *right)
{
    if (left->stats.score != right->stats.score) {
        return left->stats.score > right->stats.score ? -1 : 1;
    }
    if (left->stats.read != right->stats.read) {
        return left->stats.read > right->stats.read ? -1 : 1;
    }
    return strcmp(left->profile->user, right->profile->user);
}

int srch_leaderboard(Registry *registry, int top, RankRow *out, int capacity,
                     bool *has_more)
{
    int count = 0;
    int i;
    for (i = 0; i < MAX_PROFILES; ++i) {
        Profile *profile = &registry->profiles[i];
        if (!profile->used || count >= capacity) {
            continue;
        }
        out[count].profile = profile;
        met_user_stats(registry, profile->user, &out[count].stats);
        count += 1;
    }
    for (i = 1; i < count; ++i) {
        RankRow key = out[i];
        int j = i - 1;
        while (j >= 0 && srch_rank_compare(&out[j], &key) > 0) {
            out[j + 1] = out[j];
            --j;
        }
        out[j + 1] = key;
    }
    *has_more = count > top;
    if (count > top) {
        count = top;
    }
    return count;
}
