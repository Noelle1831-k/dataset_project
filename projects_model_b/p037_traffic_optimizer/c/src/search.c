#include "common.h"

StatusCode srch_filter(Registry *registry, const TokenList *args, char *out, size_t cap) {
    KeyValues kv;
    const char *allowed[] = {"status", "min_flow"};
    StatusCode status = lex_parse_kv(args, allowed, 2, &kv);
    if (status != ST_OK) return status;
    const char *mode = lex_kv_get(&kv, "status");
    if (mode == NULL || (strcmp(mode, "open") != 0 && strcmp(mode, "closed") != 0 &&
        strcmp(mode, "all") != 0)) return ST_BAD_ARG;
    const char *raw = lex_kv_get(&kv, "min_flow");
    int64_t minimum;
    if ((status = lex_decode_int(raw == NULL ? "0" : raw, 0, 1000000000LL, &minimum)) != ST_OK) return status;
    int count = 0;
    Road **rows = reg_ordered(registry, &count);
    if (rows == NULL && count > 0) return ST_EMPTY;
    char ids[8192] = "";
    size_t used = 0;
    int matches = 0;
    for (int index = 0; index < count; ++index) {
        Road *road = rows[index];
        bool status_match = strcmp(mode, "all") == 0 || strcmp(dom_status(road), mode) == 0;
        if (!status_match || road->flow < minimum) continue;
        size_t need = strlen(road->id) + (matches > 0 ? 1 : 0);
        if (used + need < sizeof(ids) && used + need < cap) {
            if (matches > 0) ids[used++] = ',';
            memcpy(ids + used, road->id, strlen(road->id));
            used += strlen(road->id);
            ids[used] = '\0';
        }
        matches += 1;
    }
    snprintf(out, cap, "OK FILTER status=%s count=%d roads=%s", mode, matches,
             ids[0] == '\0' ? "-" : ids);
    free(rows);
    return ST_OK;
}

static int compare_top(const void *left, const void *right) {
    const Road *a = *(Road *const *)left;
    const Road *b = *(Road *const *)right;
    int64_t ca = dom_congestion(a), cb = dom_congestion(b);
    if (ca != cb) return ca > cb ? -1 : 1;
    if (a->accidents != b->accidents) return a->accidents > b->accidents ? -1 : 1;
    return strcmp(a->id, b->id);
}

Road **srch_top(const Registry *registry, int limit, int *count) {
    int total = 0;
    Road **all = reg_ordered(registry, &total);
    if (all == NULL) {
        *count = 0;
        return NULL;
    }
    int opened = 0;
    for (int index = 0; index < total; ++index) {
        if (!all[index]->closed) all[opened++] = all[index];
    }
    qsort(all, (size_t)opened, sizeof(Road *), compare_top);
    if (opened > limit) opened = limit;
    *count = opened;
    return all;
}

void srch_top_free(Road **rows) {
    free(rows);
}

StatusCode srch_render_top(const Registry *registry, int limit, char *out, size_t cap) {
    int count = 0;
    Road **rows = srch_top(registry, limit, &count);
    if (rows == NULL || count == 0) {
        snprintf(out, cap, "-");
        free(rows);
        return ST_OK;
    }
    size_t used = 0;
    out[0] = '\0';
    for (int index = 0; index < count; ++index) {
        size_t need = strlen(rows[index]->id) + (index > 0 ? 1 : 0);
        if (used + need + 1 >= cap) break;
        if (index > 0) out[used++] = ',';
        memcpy(out + used, rows[index]->id, strlen(rows[index]->id));
        used += strlen(rows[index]->id);
        out[used] = '\0';
    }
    free(rows);
    return ST_OK;
}
