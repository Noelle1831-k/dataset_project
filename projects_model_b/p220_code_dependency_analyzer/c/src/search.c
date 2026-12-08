#include "common.h"

static int cmp_rank(const void *left, const void *right)
{
    const Node *const *a = (const Node *const *)left;
    const Node *const *b = (const Node *const *)right;
    if ((*a)->in_n != (*b)->in_n) {
        return (*a)->in_n < (*b)->in_n ? 1 : -1;
    }
    if ((*a)->loc != (*b)->loc) {
        return (*a)->loc < (*b)->loc ? 1 : -1;
    }
    return strcmp((*a)->name, (*b)->name);
}

void srch_rank(const Registry *reg, Node **out, int *n)
{
    for (int i = 0; i < reg->n_nodes; i += 1) {
        out[i] = (Node *)&reg->nodes[i];
    }
    *n = reg->n_nodes;
    qsort((void *)out, (size_t)*n, sizeof(Node *), cmp_rank);
}

int srch_impact(const Registry *reg, const char *name, const char **out, int cap)
{
    const char *seen[MAX_MODULES];
    int seen_n = 0;
    const char *queue[MAX_MODULES];
    int queue_n = 0;
    queue[queue_n] = name;
    queue_n += 1;
    int head = 0;
    while (head < queue_n) {
        const char *cur = queue[head];
        head += 1;
        for (int i = 0; i < reg->n_nodes; i += 1) {
            Node *node = (Node *)&reg->nodes[i];
            if (strcmp(node->name, cur) != 0) {
                continue;
            }
            for (int k = 0; k < node->in_n; k += 1) {
                const char *src = node->in[k];
                if (strcmp(src, name) == 0) {
                    continue;
                }
                bool known = false;
                for (int s = 0; s < seen_n; s += 1) {
                    if (strcmp(seen[s], src) == 0) {
                        known = true;
                        break;
                    }
                }
                if (!known && seen_n < MAX_MODULES && queue_n < MAX_MODULES) {
                    seen[seen_n] = src;
                    seen_n += 1;
                    queue[queue_n] = src;
                    queue_n += 1;
                }
            }
        }
    }
    int total = seen_n;
    if (total > cap) {
        total = cap;
    }
    for (int i = 0; i < total; i += 1) {
        out[i] = seen[i];
    }
    if (total > 1) {
        for (int i = 0; i < total; i += 1) {
            for (int j = i + 1; j < total; j += 1) {
                if (strcmp(out[i], out[j]) > 0) {
                    const char *swap = out[i];
                    out[i] = out[j];
                    out[j] = swap;
                }
            }
        }
    }
    return total;
}

void srch_leaderboard(Registry *reg, int64_t k, Out *out)
{
    char line[160];
    if (reg_node_count(reg) == 0) {
        snprintf(line, sizeof(line), "ERR EMPTY LEADERBOARD %" PRId64, k);
        out_push(out, line);
        return;
    }
    snprintf(line, sizeof(line), "OK LEADERBOARD %" PRId64, k);
    out_push(out, line);
    Node *ranked[MAX_MODULES];
    int count = 0;
    srch_rank(reg, ranked, &count);
    int limit = (int)k;
    if (limit > count) {
        limit = count;
    }
    for (int i = 0; i < limit; i += 1) {
        snprintf(line, sizeof(line), "%d %s in=%d out=%d loc=%" PRId64, i + 1,
                 ranked[i]->name, ranked[i]->in_n, ranked[i]->out_n, ranked[i]->loc);
        out_push(out, line);
    }
}

void srch_impact_report(Registry *reg, const char *name, Out *out)
{
    char line[256];
    Node *node = reg_find(reg, name);
    if (node == NULL) {
        snprintf(line, sizeof(line), "ERR NOENT IMPACT %s", name);
        out_push(out, line);
        return;
    }
    const char *deps[MAX_MODULES];
    int count = srch_impact(reg, name, deps, MAX_MODULES);
    snprintf(line, sizeof(line), "OK IMPACT %s dependents=%d direct=%d fanout=%d",
             name, count, node->in_n, node->out_n);
    out_push(out, line);
    size_t need = 2;
    for (int i = 0; i < count; i += 1) {
        need += strlen(deps[i]) + 1;
    }
    char *joined = (char *)malloc(need);
    char *report = (char *)malloc(need + 256);
    if (joined == NULL || report == NULL) {
        free(joined);
        free(report);
        out_push(out, "DEPENDENTS -");
        return;
    }
    size_t used = 0;
    for (int i = 0; i < count; i += 1) {
        if (i > 0) {
            joined[used] = ',';
            used += 1;
        }
        size_t part = strlen(deps[i]);
        memcpy(joined + used, deps[i], part);
        used += part;
    }
    joined[used] = '\0';
    snprintf(report, need + 256, "DEPENDENTS %s", used == 0 ? "-" : joined);
    out_push(out, report);
    free(joined);
    free(report);
}

int srch_scan_by_loc(const Registry *reg, int64_t lo, int64_t hi, const char **out)
{
    int total = 0;
    for (int i = 0; i < reg->n_nodes; i += 1) {
        if (reg->nodes[i].loc >= lo && reg->nodes[i].loc <= hi) {
            out[total] = reg->nodes[i].name;
            total += 1;
        }
    }
    return total;
}

int srch_filter_degree(const Registry *reg, int64_t min_degree, const char **out)
{
    int total = 0;
    for (int i = 0; i < reg->n_nodes; i += 1) {
        int64_t degree = (int64_t)reg->nodes[i].out_n + (int64_t)reg->nodes[i].in_n;
        if (degree >= min_degree) {
            out[total] = reg->nodes[i].name;
            total += 1;
        }
    }
    return total;
}
