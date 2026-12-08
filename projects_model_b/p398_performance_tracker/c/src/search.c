#include "common.h"

static bool srch_outranks(const Player *left, const Player *right, int index) {
    if (left->metrics[index] != right->metrics[index]) {
        return left->metrics[index] > right->metrics[index];
    }
    return strcmp(left->name, right->name) < 0;
}

static void srch_rank(Player **candidates, int count, const char *metric, int limit,
                      SearchResult *result) {
    int index = dom_metric_index(metric);
    for (int i = 1; i < count; ++i) {
        Player *item = candidates[i];
        int j = i;
        while (j > 0 && srch_outranks(item, candidates[j - 1], index)) {
            candidates[j] = candidates[j - 1];
            j -= 1;
        }
        candidates[j] = item;
    }
    result->matched = count;
    result->count = limit < count ? limit : count;
    for (int i = 0; i < result->count; ++i) {
        result->items[i] = candidates[i];
    }
}

void srch_filter(Registry *registry, const char *metric, int64_t minimum,
                 const char *sport, int limit, SearchResult *result) {
    Player *all[REG_CAP];
    Player *matches[REG_CAP];
    int total = reg_all(registry, all);
    int count = 0;
    int index = dom_metric_index(metric);
    for (int i = 0; i < total; ++i) {
        if (all[i]->metrics[index] >= minimum &&
            (strcmp(sport, "*") == 0 || strcmp(all[i]->sport, sport) == 0)) {
            matches[count++] = all[i];
        }
    }
    srch_rank(matches, count, metric, limit, result);
}

void srch_leaderboard(Registry *registry, const char *metric, int top,
                      SearchResult *result) {
    Player *all[REG_CAP];
    int total = reg_all(registry, all);
    srch_rank(all, total, metric, top, result);
}

void srch_entry_text(const SearchResult *result, const char *metric, char *out,
                     size_t cap) {
    int index = dom_metric_index(metric);
    if (result->count == 0) {
        snprintf(out, cap, "-");
        return;
    }
    size_t used = 0;
    for (int i = 0; i < result->count; ++i) {
        int written = snprintf(out + used, cap - used, "%s%s:%" PRId64,
                               i == 0 ? "" : ",", result->items[i]->name,
                               result->items[i]->metrics[index]);
        if (written < 0) {
            out[used] = '\0';
            return;
        }
        used += (size_t)written;
        if (used >= cap) {
            return;
        }
    }
}
