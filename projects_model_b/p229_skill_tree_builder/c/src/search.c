#include "common.h"

static int cmp_order(const void *left, const void *right) {
    const Node *a = (const Node *)left;
    const Node *b = (const Node *)right;
    if (a->tier != b->tier) {
        return a->tier - b->tier;
    }
    return strcmp(a->id, b->id);
}

static int cmp_top(const void *left, const void *right) {
    const Node *a = (const Node *)left;
    const Node *b = (const Node *)right;
    int64_t sa = dom_score(a);
    int64_t sb = dom_score(b);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    if (a->ranks != b->ranks) {
        return a->ranks > b->ranks ? -1 : 1;
    }
    if (a->tier != b->tier) {
        return a->tier > b->tier ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void srch_filter(const Engine *engine, int tier, bool tier_all,
                 const char *state, NodeList *out) {
    NodeList ordered;
    ordered.count = engine->reg.count;
    memcpy(ordered.nodes, engine->reg.nodes, sizeof(Node) * (size_t)ordered.count);
    qsort(ordered.nodes, (size_t)ordered.count, sizeof(Node), cmp_order);
    out->count = 0;
    for (int i = 0; i < ordered.count; i++) {
        const Node *node = &ordered.nodes[i];
        if (!tier_all && node->tier != tier) {
            continue;
        }
        const char *current = ops_node_status(engine, node);
        if (strcmp(state, "all") != 0 && strcmp(current, state) != 0) {
            continue;
        }
        out->nodes[out->count] = *node;
        out->count++;
    }
}

void srch_top(const Engine *engine, int64_t limit, NodeList *out) {
    out->count = 0;
    for (int i = 0; i < engine->reg.count; i++) {
        if (engine->reg.nodes[i].ranks > 0) {
            out->nodes[out->count] = engine->reg.nodes[i];
            out->count++;
        }
    }
    qsort(out->nodes, (size_t)out->count, sizeof(Node), cmp_top);
    if (limit >= 0 && limit < (int64_t)out->count) {
        out->count = (int)limit;
    }
}
