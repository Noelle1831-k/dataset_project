#include "common.h"

static int srch_compare(const Segment *left, const Segment *right, const char *field)
{
    int64_t lp = 0;
    int64_t rp = 0;
    if (strcmp(field, "QUALITY") == 0) {
        lp = left->quality;
        rp = right->quality;
    } else if (strcmp(field, "FLOW") == 0) {
        lp = left->flow;
        rp = right->flow;
    } else if (strcmp(field, "LENGTH") == 0) {
        lp = left->length;
        rp = right->length;
    } else if (strcmp(field, "TIME") == 0) {
        lp = dom_travel_time(left);
        rp = dom_travel_time(right);
    }
    if (lp < rp) {
        return -1;
    }
    if (lp > rp) {
        return 1;
    }
    return strcmp(left->sid, right->sid);
}

static void srch_sort(Segment *rows, int count, const char *field)
{
    int i;
    int j;
    for (i = 1; i < count; i++) {
        Segment held = rows[i];
        j = i - 1;
        while (j >= 0 && srch_compare(&rows[j], &held, field) > 0) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = held;
    }
}

static bool srch_matches(const Segment *seg, const char *cls, int64_t min_quality,
                         int64_t max_flow)
{
    if (cls[0] != '\0' && strcmp(seg->cls, cls) != 0) {
        return false;
    }
    if (min_quality >= 0 && seg->quality < min_quality) {
        return false;
    }
    if (max_flow >= 0 && seg->flow > max_flow) {
        return false;
    }
    return true;
}

StatusCode srch_filter(const Registry *reg, const ParsedLine *parsed,
                       Segment *rows, int cap, int *matched, int *kept)
{
    static const char *const CLASSES[3] = {"HWY", "ART", "LOC"};
    static const char *const FIELDS[5] = {"ID", "QUALITY", "FLOW", "LENGTH", "TIME"};
    static const char *const ORDERS[2] = {"ASC", "DESC"};
    char cls[4];
    char field[16];
    char order[8];
    int64_t min_quality = 0;
    int64_t max_flow = 0;
    int64_t limit = 0;
    int total;
    int i;
    StatusCode status;
    status = lex_enum(parsed, "class", CLASSES, 3, false, "", cls, sizeof(cls));
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(parsed, "min_quality", 0, 100, false, -1, &min_quality);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(parsed, "max_flow", 0, 1000, false, -1, &max_flow);
    if (status != ST_OK) {
        return status;
    }
    status = lex_enum(parsed, "sort", FIELDS, 5, false, "ID", field, sizeof(field));
    if (status != ST_OK) {
        return status;
    }
    status = lex_enum(parsed, "order", ORDERS, 2, false, "ASC", order, sizeof(order));
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(parsed, "limit", 0, 100, false, 100, &limit);
    if (status != ST_OK) {
        return status;
    }
    total = reg_ordered(reg, rows, cap);
    i = 0;
    while (i < total) {
        if (!srch_matches(&rows[i], cls, min_quality, max_flow)) {
            int k;
            for (k = i; k + 1 < total; k++) {
                rows[k] = rows[k + 1];
            }
            total -= 1;
            continue;
        }
        i += 1;
    }
    srch_sort(rows, total, field);
    if (strcmp(order, "DESC") == 0) {
        int left = 0;
        int right = total - 1;
        while (left < right) {
            Segment held = rows[left];
            rows[left] = rows[right];
            rows[right] = held;
            left += 1;
            right -= 1;
        }
    }
    *matched = total;
    *kept = total;
    if ((int64_t)total > limit) {
        *kept = (int)limit;
    }
    return ST_OK;
}

static int srch_cmp_node(const void *left, const void *right)
{
    return strcmp((const char *)left, (const char *)right);
}

static int srch_node_index(char nodes[][17], int count, const char *name)
{
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(nodes[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

StatusCode srch_route(const Registry *reg, const char *src, const char *dst,
                      const char *pref, int64_t *cost, int64_t *hops,
                      char *path, size_t cap)
{
    Segment ordered[REG_MAX_ROWS];
    char nodes[NODE_MAX][17];
    int64_t dist[NODE_MAX];
    int64_t hop_count[NODE_MAX];
    int prev[NODE_MAX];
    bool settled[NODE_MAX];
    int nsegs;
    int ncount = 0;
    int start = -1;
    int finish = -1;
    int i;
    int j;

    if (strcmp(src, dst) == 0) {
        *cost = 0;
        *hops = 0;
        snprintf(path, cap, "%s", src);
        return ST_OK;
    }
    nsegs = reg_ordered(reg, ordered, REG_MAX_ROWS);
    for (i = 0; i < nsegs; i++) {
        const char *ends[2] = {ordered[i].a, ordered[i].b};
        int e;
        for (e = 0; e < 2; e++) {
            if (ncount < NODE_MAX && srch_node_index(nodes, ncount, ends[e]) < 0) {
                strcpy(nodes[ncount], ends[e]);
                ncount += 1;
            }
        }
    }
    qsort(nodes, (size_t)ncount, sizeof(nodes[0]), srch_cmp_node);
    start = srch_node_index(nodes, ncount, src);
    finish = srch_node_index(nodes, ncount, dst);
    if (start < 0 || finish < 0) {
        return ST_NO_ROUTE;
    }
    for (i = 0; i < ncount; i++) {
        dist[i] = -1;
        hop_count[i] = 0;
        prev[i] = -1;
        settled[i] = false;
    }
    dist[start] = 0;
    while (true) {
        int best = -1;
        int cur;
        for (i = 0; i < ncount; i++) {
            if (settled[i] || dist[i] < 0) {
                continue;
            }
            if (best < 0) {
                best = i;
                continue;
            }
            if (dist[i] < dist[best] ||
                (dist[i] == dist[best] &&
                 (hop_count[i] < hop_count[best] ||
                  (hop_count[i] == hop_count[best] && strcmp(nodes[i], nodes[best]) < 0)))) {
                best = i;
            }
        }
        if (best < 0) {
            break;
        }
        cur = best;
        settled[cur] = true;
        if (cur == finish) {
            break;
        }
        for (i = 0; i < nsegs; i++) {
            const Segment *seg = &ordered[i];
            const char *other = NULL;
            int other_idx;
            int64_t cand_dist;
            int64_t cand_hops;
            if (strcmp(seg->a, nodes[cur]) == 0) {
                other = seg->b;
            } else if (strcmp(seg->b, nodes[cur]) == 0) {
                other = seg->a;
            } else {
                continue;
            }
            other_idx = srch_node_index(nodes, ncount, other);
            if (other_idx < 0 || settled[other_idx]) {
                continue;
            }
            cand_dist = dist[cur] + dom_weight(seg, pref);
            cand_hops = hop_count[cur] + 1;
            if (dist[other_idx] < 0 || cand_dist < dist[other_idx] ||
                (cand_dist == dist[other_idx] && cand_hops < hop_count[other_idx])) {
                dist[other_idx] = cand_dist;
                hop_count[other_idx] = cand_hops;
                prev[other_idx] = cur;
            }
        }
    }
    if (dist[finish] < 0) {
        return ST_NO_ROUTE;
    }
    *cost = dist[finish];
    *hops = hop_count[finish];
    {
        int chain[NODE_MAX];
        int depth = 0;
        int walk = finish;
        size_t used = 0;
        while (walk >= 0 && depth < NODE_MAX) {
            chain[depth] = walk;
            depth += 1;
            if (walk == start) {
                break;
            }
            walk = prev[walk];
        }
        for (j = depth - 1; j >= 0; j--) {
            size_t need = strlen(nodes[chain[j]]) + (used > 0 ? 2u : 1u);
            if (used + need > cap) {
                return ST_EMPTY;
            }
            if (used > 0) {
                path[used] = '>';
                used += 1;
            }
            strcpy(path + used, nodes[chain[j]]);
            used += strlen(nodes[chain[j]]);
        }
    }
    return ST_OK;
}
